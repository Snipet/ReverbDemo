const fs = require('fs');
const path = require('path');
const dotenv = require('dotenv');
const { spawn } = require('child_process');
dotenv.config();

const shaderc_path = process.env.SHADERC_PATH || 'shaderc'; // Default to 'shaderc' if not set in .env

/**
 * Converts a binary file to a C++ static hex array.
 * @param {string} filePath - Path to the input file.
 * @param {string} arrayName - Name for the C++ array (e.g., vs_custom_tmp).
 * @returns {string} - C++ array declaration as a string.
 */
function convertFileToCppHexArray(filePath, arrayName = 'vs_custom_tmp') {
  console.log(`Converting file: ${filePath} to C++ hex array named: ${arrayName}`);
  const absPath = path.resolve(filePath);
  const buffer = fs.readFileSync(absPath);

  const hexArray = [];
  for (let i = 0; i < buffer.length; i++) {
    hexArray.push(`0x${buffer[i].toString(16).padStart(2, '0')}`);
  }

  const hexFormatted = hexArray.map((val, idx) => {
    return val + (idx < buffer.length - 1 ? ',' : '');
  }).join('');

  return `static const unsigned char ${arrayName}[] = { ${hexFormatted}};\n`;
}


/**
 * Runs an executable with given args using spawn.
 * @param {string} exePath Full path to the executable
 * @param {string[]} args Command-line arguments
 */
function runExecutable(exePath, args = []) {
  const child = spawn(exePath, args, { shell: false });

  child.stdout.on('data', data => {
    process.stdout.write(data);
  });

  child.stderr.on('data', data => {
    process.stderr.write(data);
  });

  child.on('error', err => {
    console.error(`Execution error: ${err.message}`);
  });

  child.on('close', code => {
    console.log(`Process exited with code ${code}`);
  });

  //Wait for the process to finish

}

function buildShader(shaderPath, outputPath) {
  const includeDir = path.dirname(shaderPath);
  const shaderName = path.basename(shaderPath, path.extname(shaderPath));
  if(shaderName === "varying.def"){return;} // Skip the varying.def.sc file, it is not a shader
  const shaderType = shaderName.substring(0, 2) === 'fs' ? 'fragment' : 'vertex'; // Determine shader type based on filename
  const shadercArgs = [
    '-f', shaderPath, // Input shader file
    '-o', outputPath, // Output file
    '-i', includeDir, // Include directory
    '-i', process.env.SHADER_INCLUDE_PATH, // Include directory
    '--type', shaderType, // Shader type (vertex or fragment)
    '--platform', 'windows',
    '-p', "s_4_0",
    '-O3'
  ]
  runExecutable(shaderc_path, shadercArgs);
}

function createShaderFile(shaderFilePath, outputDir){
  let output = "";
  let name = path.basename(shaderFilePath, path.extname(shaderFilePath));
  //name = name + "_" + path.extname(shaderFilePath).substring(1); // Append the extension type to the name (e.g., fs_glitch -> fs_glitch_fs)
  output += "// Generated file, do not edit\n";
  output += "#include \"embedded_file.h\"\n";
  output += "namespace resources::shaders {\n";
  output += "static const char " + name + "_name[] = \"" + name + "\";\n";
  output += convertFileToCppHexArray(shaderFilePath, name + "_tmp");
  output += `::visage::EmbeddedFile  ${name} = { ${name}_name, (const char*)${name}_tmp, sizeof(${name}_tmp) };\n`;
  output += "}\n";
  
  const outputFilePath = path.join(outputDir, name + ".cpp");
  fs.writeFileSync(outputFilePath, output, 'utf-8');
}


function findSCFiles(dir, results = []) {
  return findFilesWithExtension(dir, '.sc', results);
}

function findFilesWithExtension(dir, ext, results = []) {
  const files = fs.readdirSync(dir, { withFileTypes: true });

  for (const file of files) {
    const fullPath = path.join(dir, file.name);
    if (file.isDirectory()) {
      findSCFiles(fullPath, results);
    } else if (file.isFile() && path.extname(file.name) === ext) {
      results.push(fullPath);
    }
  }

  return results;
}

//Not finished yet, but this will create a header file with all the shaders
function createHeaderFile(shaders, outputDir) {
  let output = "";
  output += "// Generated file, do not edit\n";
  output += "#pragma once\n\n";
  output += "#include \"embedded_file.h\"\n";
  output += "#include <string>\n";
  output += "namespace resources::shaders {\n";
  output += "::visage::EmbeddedFile getFileByName(const std::string& filename);\n";
  for(const shader of shaders) {
    const name = path.basename(shader, path.extname(shader));
    output += `extern ::visage::EmbeddedFile ${name};\n`;
  }
  output += "}\n";
  fs.writeFileSync(path.join(outputDir, 'shaders.h'), output, 'utf-8');
}

function createShaders(shaderDir){
  const outDir = shaderDir + '/out';
  if (!fs.existsSync(outDir)) {
    fs.mkdirSync(outDir, { recursive: true });
  }
  const scFiles = findSCFiles(shaderDir);
  scFiles.forEach(file => {
    createShaderFile(file, outDir);
    console.log(`Built shader: ${file}`);
  });
}

function buildShaders(shaderDir, outputDir) {
  const scFiles = findSCFiles(shaderDir);
  if(!fs.existsSync(outputDir)) {
    fs.mkdirSync(outputDir, { recursive: true });
  }
  scFiles.forEach(file => {
    const outputFile = path.join(outputDir, path.basename(file, path.extname(file))) + '.out'; // Output file will have .out extension
    buildShader(file, outputFile);
    console.log(`Built shader: ${file} -> ${outputFile}`);
  });
}

function buildEmbeddedShaders(binDir, embeddedDir) {
  //Find all files in the output directory
  const outputFiles = fs.readdirSync(binDir);
  console.log(outputFiles);
  if(!fs.existsSync(embeddedDir)) {
    fs.mkdirSync(embeddedDir, { recursive: true });
  }
  outputFiles.forEach(file => {
    //console.log(path.join(outputDir, file));
    createShaderFile(path.join(binDir, file), embeddedDir);
  });

  createHeaderFile(outputFiles, embeddedDir);
}

//buildShader('../../shaders/fs_glitch.sc', '../../shaders/fs_glitch.out');
// const out = convertFileToCppHexArray('../../shaders/fs_glitch.sc', 'fs_glitch_tmp');
// //Save out to a file
// fs.writeFileSync('../../shaders/fs_glitch_tmp.h', out, 'utf-8');

//STAGE 2: Create C++ files from .sc files
//createShaderFile('../../shaders/fs_glitch.sc', '../../shaders/out');
// fs.writeFileSync('../../shaders/fs_glitch.cpp', output, 'utf-8');

//STAGE 3: Find all .sc files and create C++ files for each
//console.log(findSCFiles('../../shaders'));

//STAGE 4: Build all shaders in the shaders directory
//createShaders('../../shaders');

//buildShaders('../../shaders', '../../shaders/output');

function main(){
  const arg = process.argv[2];
  switch(arg) {
    case 'build':
      buildShaders('../../shaders', '../../shaders/output');
      break
    case 'embedded':
      buildEmbeddedShaders('../../shaders/output', '../../shaders/embedded');
      break;
    default:
      console.log('Usage: node build_shaders.js [build|create|embedded]');
  }
}

main();