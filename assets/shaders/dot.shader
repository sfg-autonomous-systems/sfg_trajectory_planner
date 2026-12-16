#version 330 core

#pragma stage vertex
layout(location = 0) in vec3 a_PositionWs;
layout(location = 1) in float a_RadiusSs;
layout(location = 2) in vec4 a_Color;

uniform mat4 u_WsToCsMatrix;

out vec4 v_Color;

void main() {
    v_Color = a_Color;
    gl_Position = u_WsToCsMatrix * vec4(a_PositionWs, 1.0);
    gl_PointSize = 2.0 * a_RadiusSs;
}

#pragma stage fragment
in vec4 v_Color;

out vec4 f_Color;

void main() {
    // Cut the square point into a circle by comparing the squared distance to the squared radius.
    vec2 offset = gl_PointCoord - vec2(0.5);
    if(dot(offset, offset) > 0.25)
    {
        discard;
    }
    f_Color = v_Color;
}
