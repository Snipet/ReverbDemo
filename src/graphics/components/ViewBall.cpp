#include "ViewBall.h"
#include "../IApp.h"
#include "cmake_build/embedded_image.h"
#include "embedded/shaders.h"

#define NPOINTS 50

using namespace visage::dimension;




static float getPhase(int i, int numPoints, int sub) { return (float)i / (float)(numPoints - sub) * 2.f * 3.1415926535897; }
static float getValueFromDisplay(int i, int numPoints, float* arr) {
  float p = 0.f;
  i = i % numPoints;
  if (i >= numPoints / 2)
  {
    p = arr[numPoints - i - 1];
  }
  else
  {
    p = arr[i];
  }
  return p;
}

void ViewBall::draw(visage::Canvas& canvas)
{
  //canvas.setColor(0xff0000ff);
  //canvas.fill(0.f, 0.f, width(), height());
  float centerx = width() / 2.f;
  float centery = height() / 2.f;
  float r = width() * 0.9;
  float x = centerx - r * 0.5;
  float y = centery - r * 0.5;
  //visage::Brush gradient = visage::Brush::horizontal(visage::Gradient(0xff000000, 0xffffffff));
  //canvas.setColor(0xff404040);
  //// canvas.rectangle(0.f, 0.f, this->width(), this->height());
  ////canvas.circle(x, y, r);
  ////canvas.setColor(0xff22aaff);
  ////canvas.ring(x, y, r, 3.f);

  canvas.shader(&background_shader, 0, 0, width(), height());

  float vr = r * 0.5f;
  fftLinearToLog(freq_data, 1024, 44100.f, 20.f, 22000.f, -100.f);
  int numPoints = NPOINTS * 2;
  for (int i = 0; i < numPoints; i++)
  {
    float p = getValueFromDisplay(i, numPoints, freq_display);
    float p2 = getValueFromDisplay(i + 1, numPoints, freq_display);
    float boost = p * 3.f;
    p = (p + 0.1) * vr;
    p2 = (p2 + 0.1) * vr;
    //p = 50.f;
    //p2 = 50.f;
    float phase = getPhase(i, numPoints, 1);
    //x = (phase * width()) * 0.75 + 0.125 * width();
    //y = centery - centery * p;
     x = sin(phase) * p + centerx;
     y = cos(phase) * p + centery;
     float x2 = sin(phase) * p * 0.5 + centerx;
     float y2 = cos(phase) * p * 0.5 + centery;
    visualizer->setXAt(i, x);
    visualizer->setYAt(i, y);
    visualizer->setBoostAt(i, boost);
  }
  //canvas.setColor(0xffff0000);
  //canvas.triangle(0, 0, width(), 0, 0, height());
  redraw();
}

/* ---------------------------------------------------------------------------
   Converts an array of linear‑frequency FFT magnitudes to a log‑spaced array.
   The result is laid out              {f0, a0,  f1, a1,  … }  (length = 2⋅M).
   ---------------------------------------------------------------------------
   ‑ linearBins   :  magnitude spectrum, length N  (N = FFTsize / 2)
   ‑ sampleRate   :  Hz
   ‑ minFreq/max  :  first and last centre frequencies to keep (Hz)
   ‑ minDb        :  floor level in dBFS (e.g. –100 dB); values below are clamped
   ‑ outBins      :  M, number of log points you want between minFreq and maxFreq
   ---------------------------------------------------------------------------*/
void ViewBall::fftLinearToLog(const float* linearBins, std::size_t N, float sampleRate, float minFreq, float maxFreq, float minDb)
{
  const size_t outBins = freq_display_size;
  const float nyquist = 0.5f * sampleRate;
  if (minFreq < 0.f || maxFreq > nyquist || minFreq >= maxFreq)
    throw std::invalid_argument("illegal minFreq / maxFreq");

  /* -------- pre‑compute helpers -------- */
  const float binHz = sampleRate / (2.f * static_cast<float>(N)); // Δf
  const float minMagLin = std::pow(10.f, minDb * 0.05f);          // dB → linear
  const float logStep = std::pow(maxFreq / minFreq, 1.f / (outBins - 1));

  std::vector<float> out;
  out.reserve(outBins * 2);

  for (std::size_t i = 0; i < outBins; ++i)
  {
    /* centre frequency of this log bin */
    const float f = minFreq * std::pow(logStep, static_cast<float>(i));
    const float bin = f / binHz; // real‑valued index
    const auto idx = static_cast<std::size_t>(bin);

    /* guarded linear interpolation between the two nearest FFT bins */
    const float alpha = bin - static_cast<float>(idx);
    const float m0 = (idx < N) ? linearBins[idx] : 0.f;
    const float m1 = (idx + 1 < N) ? linearBins[idx + 1] : 0.f;
    float magLin = (1.f - alpha) * m0 + alpha * m1;

    /* amplitude ‑‑> dB, clamp, then normalise to [0,1] */
    magLin = std::max(magLin, minMagLin); // floor before log
    float magDb = 20.f * std::log10(magLin);
    float normAmp = (magDb - minDb) * (1.f / -minDb); // minDb → 0 ,   0 dB → 1

    // out.push_back(f);
    // out.push_back(normAmp);
    int i2 = i * 2;
    // freq_display[i2] = f;
    freq_display[i] = normAmp;
  }
}

ViewBall::ViewBall(const PlugState& p)
  : background_shader(resources::shaders::vs_shader_quad, resources::shaders::fs_shader_quad, visage::BlendMode::Alpha)
{
  plug_state = p;
  visualizer = std::make_unique<visage::GraphLine>(NPOINTS * 2);
  bloom.setBloomSize(11.0f);
  bloom.setBloomIntensity(0.75f);
  visualizer->setPostEffect(&bloom);
  visualizer->setPalette(&palette);
  visualizer->palette()->setColor(visage::GraphLine::LineColor, 0xffffffff);
  //addChild(background.get());
  addChild(visualizer.get());

  this->layout().setPadding(0.f);
  this->layout().setMargin(0.f);

  freq_display_size = NPOINTS;
  freq_display = new float[freq_display_size];
  for (int i = 0; i < freq_display_size; i++)
  {
    freq_display[i] = 0;
  }
}

void ViewBall::resized()
{
  visualizer->setBounds(0.f, 0.f, width(), height());
  //visualizer_accent.setBounds(0.f, 0.f, width(), height());
  //ring_shadow.setBounds(0.f, 0.f, width(), height());
  //overlay.setBounds(0.f, 0.f, width(), height());
}