$input v_coordinates, v_dimensions, v_shader_values, v_position, v_gradient_pos, v_gradient_color_pos

#include <shader_include.sh>

uniform vec4 u_time;
uniform vec4 u_color_mult;

SAMPLER2D(s_gradient, 0);


float smoothy(float d, float s, float pos){
  return (tanh(s * (d - pos)) + 1.0) * 0.5;
}

float smoothring(float d, float s, float pos, float width){
  float a = smoothy(d, s, pos + width);
  float b = smoothy(1.0 - d, s, 1.0 - pos + width);
  return clamp(1.0 - (a + b), 0.0, 1.0);
}

float smoothindicator(float x){
  return clamp(1.0 - 1000000 * x * x * x * x * x * x, 0.0, 1.0);
}

float smoothgrad(float d, float pos){
  float t = (1.0 / (pos * 0.5)) * (d - 0.5 * pos);
  if(d > pos / 2){
    return t * t * t * t * t * t * t;
  }else{
    return 0.0;
  }
}

float grad2(float d, float pos){
    return clamp(tanh(12.0 * (1.0 - d / pos)), 0.0, 1.0);
}

void main() {
  vec2 gradient_pos = gradient(v_gradient_color_pos.xy, v_gradient_color_pos.zw, v_gradient_pos.xy, v_gradient_pos.zw, v_position);
  vec4 input_values = u_color_mult * texture2D(s_gradient, gradient_pos);
  const float body_radius = 0.8;
  const float ring_width = 0.02;
  const float ring_radius = body_radius;
  const float indicator_radius = 0.5;
  float indicator_phase = input_values.z * M_PI * 2.0;
  vec2 indicator_pos = vec2(sin(indicator_phase) * indicator_radius, cos(indicator_phase) * indicator_radius);
  float indicator_d = length(v_coordinates + indicator_pos);
  float indicator_mask = smoothindicator(indicator_d);

  float d = length(v_coordinates);
  float body_mask = clamp(1.0 - smoothy(d, 100.0, body_radius), 0.0, 1.0);
  float body_grad = grad2(d, body_radius) * 0.1 + 0.3;
  float indicator_color_val = grad2(indicator_d, 0.1);
  vec4 indicator = vec4(indicator_color_val,indicator_color_val,indicator_color_val,1.0);

  body_mask = clamp(body_mask - indicator_mask, 0.0, 1.0);
  
  vec4 body = vec4(body_grad, body_grad, body_grad, 1.0);

  vec4 outside_decay = vec4(0.0, 0.0, 0.0, 1.0);
  float outside_decay_mask = smoothring(d, 200.0, ring_radius + 0.1, 0.1) * 0.2;
  outside_decay_mask = clamp(outside_decay_mask * (1.0 - smoothy(d, 20.0, 0.85)), 0.0, 1.0);

  gl_FragColor = body * body_mask + indicator * indicator_mask + outside_decay * outside_decay_mask;
}

