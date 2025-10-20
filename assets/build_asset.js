const fs = require('fs');
const path = require('path');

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

function convertFilename(filename) {
  // Convert filename to a valid C++ identifier
  return filename.replace(/[^a-zA-Z0-9_]/g, '_').replace(/^\d/, '_$&').toLowerCase(); // Replace non-alphanumeric characters with underscores and ensure it doesn't start with a digit
}

function createHeaderFile(assets, type, outputDir) {
  let output = "";
  output += "// Generated file, do not edit\n";
  output += "#pragma once\n\n";
  output += "#include \"embedded_file.h\"\n";
  output += "#include <string>\n";
  output += `namespace resources::${type}s {\n`;
  output += "::visage::EmbeddedFile getFileByName(const std::string& filename);\n";
  for(const asset of assets) {
    const name = convertFilename(path.basename(asset, path.extname(asset)));
    output += `extern ::visage::EmbeddedFile ${name};\n`;
  }
  output += "}\n";
  fs.writeFileSync(path.join(outputDir, `${type}s.h`), output, 'utf-8');
}


function createAssetCPPFile(assetPath, type, outputDir){
  let output = "";
  let name = convertFilename(path.basename(assetPath, path.extname(assetPath)));
  //name = name + "_" + path.extname(shaderFilePath).substring(1); // Append the extension type to the name (e.g., fs_glitch -> fs_glitch_fs)
  output += "// Generated file, do not edit\n";
  output += "#include \"embedded_file.h\"\n";
  output += `namespace resources::${type}s {\n`;
  output += "static const char " + name + "_name[] = \"" + name + "\";\n";
  output += convertFileToCppHexArray(assetPath, name + "_tmp");
  output += `::visage::EmbeddedFile  ${name} = { ${name}_name, (const char*)${name}_tmp, sizeof(${name}_tmp) };\n`;
  output += "}\n";
  
  const outputFilePath = path.join(outputDir, name + ".cpp");
  fs.writeFileSync(outputFilePath, output, 'utf-8');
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

function buildAsset(type, ext) {
  currentDir = path.dirname(__filename);
  console.log(`Building ${type}s in directory: ${currentDir}`);

  const fontDir = path.join(currentDir, `${type}s`);
  if (!fs.existsSync(fontDir)) {
    console.error(`${type}s directory does not exist: ${fontDir}`);
    return;
  }

  const fontFiles = findFilesWithExtension(fontDir, `.${ext}`);
  if (fontFiles.length === 0) {
    console.error(`No ${type} files found in directory: ${fontDir}`);
    return;
  }

  console.log(`Found ${fontFiles.length} ${type} files.`);
  for (const fontFile of fontFiles) {
    console.log(`Processing ${type} file: ${fontFile}`);
    createAssetCPPFile(fontFile, type, fontDir);
  }
  createHeaderFile(fontFiles, type, fontDir);
}


// const convertedfile = convertFileToCppHexArray("Montserrat-Light.ttf", "montserrat");
// fs.writeFileSync('font.cpp', convertedfile, 'utf-8');
buildAsset("font", "ttf");
buildAsset("svg", "svg");