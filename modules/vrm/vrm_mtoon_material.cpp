/**************************************************************************/
/*  vrm_mtoon_material.cpp                                                */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "vrm_mtoon_material.h"

#include "scene/resources/shader.h"

Ref<Shader> VRMMToonMaterial::mtoon_shader;
Ref<Shader> VRMMToonMaterial::mtoon_shader_transparent;

String VRMMToonMaterial::get_mtoon_shader_code(bool p_transparent) {
	String code;
	code += "shader_type spatial;\n";
	if (p_transparent) {
		code += "render_mode blend_mix, depth_draw_opaque, cull_back, diffuse_toon, specular_toon;\n";
	} else {
		code += "render_mode blend_mix, depth_draw_opaque, cull_back, diffuse_toon, specular_toon, unshaded;\n";
	}
	code += "\n";

	// Uniforms.
	code += "uniform vec4 lit_color : source_color = vec4(1.0, 1.0, 1.0, 1.0);\n";
	code += "uniform sampler2D lit_texture : source_color, filter_linear_mipmap;\n";
	code += "uniform vec4 shade_color : source_color = vec4(0.9, 0.9, 0.9, 1.0);\n";
	code += "uniform sampler2D shade_texture : source_color, filter_linear_mipmap;\n";
	code += "\n";
	code += "uniform sampler2D normal_map_texture : hint_normal, filter_linear_mipmap;\n";
	code += "uniform float normal_map_scale : hint_range(-1.0, 1.0) = 1.0;\n";
	code += "\n";
	code += "uniform float shading_shift : hint_range(-1.0, 1.0) = 0.0;\n";
	code += "uniform float shading_toony : hint_range(0.0, 1.0) = 0.9;\n";
	code += "uniform sampler2D shading_shift_texture : filter_linear_mipmap;\n";
	code += "uniform float shading_shift_texture_scale = 1.0;\n";
	code += "\n";
	code += "uniform float gi_equalization : hint_range(0.0, 1.0) = 0.9;\n";
	code += "\n";
	code += "uniform vec4 emission_color : source_color = vec4(0.0, 0.0, 0.0, 1.0);\n";
	code += "uniform sampler2D emission_texture : source_color, filter_linear_mipmap;\n";
	code += "\n";
	code += "uniform sampler2D matcap_texture : source_color, filter_linear_mipmap;\n";
	code += "\n";
	code += "uniform vec4 rim_color : source_color = vec4(0.0, 0.0, 0.0, 1.0);\n";
	code += "uniform float rim_fresnel_power : hint_range(0.0, 100.0) = 1.0;\n";
	code += "uniform float rim_lift : hint_range(0.0, 1.0) = 0.0;\n";
	code += "uniform sampler2D rim_texture : source_color, filter_linear_mipmap;\n";
	code += "uniform float rim_lighting_mix : hint_range(0.0, 1.0) = 0.0;\n";
	code += "\n";
	code += "uniform float alpha_cutoff : hint_range(0.0, 1.0) = 0.5;\n";
	code += "uniform int transparent_mode = 0;\n";
	code += "\n";
	code += "uniform sampler2D uv_animation_mask_texture : filter_linear_mipmap;\n";
	code += "uniform float uv_animation_scroll_x_speed = 0.0;\n";
	code += "uniform float uv_animation_scroll_y_speed = 0.0;\n";
	code += "uniform float uv_animation_rotation_speed = 0.0;\n";
	code += "\n";

	// Vertex function.
	code += "varying vec2 uv_animated;\n";
	code += "\n";
	code += "void vertex() {\n";
	code += "\tuv_animated = UV;\n";
	code += "\tfloat anim_mask = texture(uv_animation_mask_texture, UV).r;\n";
	code += "\tfloat rot = uv_animation_rotation_speed * TIME * anim_mask;\n";
	code += "\tmat2 rot_mat = mat2(vec2(cos(rot), -sin(rot)), vec2(sin(rot), cos(rot)));\n";
	code += "\tvec2 center = vec2(0.5, 0.5);\n";
	code += "\tuv_animated = rot_mat * (uv_animated - center) + center;\n";
	code += "\tuv_animated += vec2(uv_animation_scroll_x_speed, uv_animation_scroll_y_speed) * TIME * anim_mask;\n";
	code += "}\n";
	code += "\n";

	// Fragment function.
	code += "void fragment() {\n";
	code += "\tvec4 lit_col = lit_color * texture(lit_texture, uv_animated);\n";
	code += "\tvec4 shade_col = shade_color * texture(shade_texture, uv_animated);\n";
	code += "\n";
	code += "\t// Normal map.\n";
	code += "\tvec3 normal_tex = texture(normal_map_texture, uv_animated).rgb;\n";
	code += "\tNORMAL_MAP = normal_tex;\n";
	code += "\tNORMAL_MAP_DEPTH = normal_map_scale;\n";
	code += "\n";
	code += "\t// Shading shift from texture.\n";
	code += "\tfloat shift_tex = texture(shading_shift_texture, uv_animated).r * shading_shift_texture_scale;\n";
	code += "\n";
	code += "\t// Toon shading with dot product.\n";
	code += "\tfloat n_dot_l = dot(NORMAL, LIGHT);\n";
	code += "\tfloat shading = (n_dot_l + 1.0) * 0.5;\n";
	code += "\tshading = shading + shading_shift + shift_tex;\n";
	code += "\n";
	code += "\t// Apply toony gradient.\n";
	code += "\tfloat edge0 = shading_toony * 0.5;\n";
	code += "\tfloat edge1 = 1.0 - (1.0 - shading_toony) * 0.5;\n";
	code += "\tshading = smoothstep(edge0, edge1, shading);\n";
	code += "\n";
	code += "\tvec3 base_color = mix(shade_col.rgb, lit_col.rgb, shading);\n";
	code += "\n";
	code += "\t// Emission.\n";
	code += "\tvec3 emission = emission_color.rgb * texture(emission_texture, uv_animated).rgb;\n";
	code += "\n";
	code += "\t// Rim lighting.\n";
	code += "\tfloat fresnel = pow(1.0 - abs(dot(NORMAL, VIEW)), rim_fresnel_power);\n";
	code += "\tfresnel = clamp(fresnel + rim_lift, 0.0, 1.0);\n";
	code += "\tvec3 rim_tex = texture(rim_texture, uv_animated).rgb;\n";
	code += "\tvec3 rim = rim_color.rgb * rim_tex * fresnel;\n";
	code += "\trim = rim * mix(vec3(1.0), base_color, rim_lighting_mix);\n";
	code += "\n";
	code += "\t// Matcap.\n";
	code += "\tvec2 matcap_uv = (NORMAL.xy * mat3(VIEW_MATRIX)).xy * 0.5 + 0.5;\n";
	code += "\tvec3 matcap = texture(matcap_texture, matcap_uv).rgb;\n";
	code += "\n";
	code += "\tALBEDO = base_color + emission + rim + matcap;\n";
	code += "\n";
	code += "\t// Alpha handling.\n";
	code += "\tfloat alpha = lit_col.a;\n";
	code += "\tif (transparent_mode == 1) {\n";
	code += "\t\tif (alpha < alpha_cutoff) { discard; }\n";
	code += "\t\talpha = 1.0;\n";
	code += "\t}\n";
	code += "\tALPHA = alpha;\n";
	code += "}\n";

	return code;
}

void VRMMToonMaterial::_create_shaders() {
	if (mtoon_shader.is_null()) {
		mtoon_shader.instantiate();
		mtoon_shader->set_code(get_mtoon_shader_code(false));
	}
	if (mtoon_shader_transparent.is_null()) {
		mtoon_shader_transparent.instantiate();
		mtoon_shader_transparent->set_code(get_mtoon_shader_code(true));
	}
}

void VRMMToonMaterial::_update_shader() {
	_create_shaders();
	if (transparent_mode == TRANSPARENT_MODE_TRANSPARENT) {
		set_shader(mtoon_shader_transparent);
	} else {
		set_shader(mtoon_shader);
	}
}

void VRMMToonMaterial::_sync_parameters() {
	set_shader_parameter("lit_color", lit_color);
	set_shader_parameter("shade_color", shade_color);
	set_shader_parameter("normal_map_scale", normal_scale);
	set_shader_parameter("shading_shift", shading_shift);
	set_shader_parameter("shading_toony", shading_toony);
	set_shader_parameter("shading_shift_texture_scale", shading_shift_texture_scale);
	set_shader_parameter("gi_equalization", gi_equalization);
	set_shader_parameter("emission_color", emission_color);
	set_shader_parameter("rim_color", rim_color);
	set_shader_parameter("rim_fresnel_power", rim_fresnel_power);
	set_shader_parameter("rim_lift", rim_lift);
	set_shader_parameter("rim_lighting_mix", rim_lighting_mix);
	set_shader_parameter("alpha_cutoff", alpha_cutoff);
	set_shader_parameter("transparent_mode", (int)transparent_mode);
	set_shader_parameter("uv_animation_scroll_x_speed", uv_animation_scroll_x_speed);
	set_shader_parameter("uv_animation_scroll_y_speed", uv_animation_scroll_y_speed);
	set_shader_parameter("uv_animation_rotation_speed", uv_animation_rotation_speed);

	if (lit_texture.is_valid()) {
		set_shader_parameter("lit_texture", lit_texture);
	}
	if (shade_texture.is_valid()) {
		set_shader_parameter("shade_texture", shade_texture);
	}
	if (normal_texture.is_valid()) {
		set_shader_parameter("normal_map_texture", normal_texture);
	}
	if (shading_shift_texture.is_valid()) {
		set_shader_parameter("shading_shift_texture", shading_shift_texture);
	}
	if (emission_texture.is_valid()) {
		set_shader_parameter("emission_texture", emission_texture);
	}
	if (matcap_texture.is_valid()) {
		set_shader_parameter("matcap_texture", matcap_texture);
	}
	if (rim_texture.is_valid()) {
		set_shader_parameter("rim_texture", rim_texture);
	}
	if (uv_animation_mask_texture.is_valid()) {
		set_shader_parameter("uv_animation_mask_texture", uv_animation_mask_texture);
	}
}

VRMMToonMaterial::VRMMToonMaterial() {
	_update_shader();
	_sync_parameters();
}

void VRMMToonMaterial::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_transparent_mode", "mode"), &VRMMToonMaterial::set_transparent_mode);
	ClassDB::bind_method(D_METHOD("get_transparent_mode"), &VRMMToonMaterial::get_transparent_mode);

	ClassDB::bind_method(D_METHOD("set_alpha_cutoff", "cutoff"), &VRMMToonMaterial::set_alpha_cutoff);
	ClassDB::bind_method(D_METHOD("get_alpha_cutoff"), &VRMMToonMaterial::get_alpha_cutoff);

	ClassDB::bind_method(D_METHOD("set_lit_color", "color"), &VRMMToonMaterial::set_lit_color);
	ClassDB::bind_method(D_METHOD("get_lit_color"), &VRMMToonMaterial::get_lit_color);
	ClassDB::bind_method(D_METHOD("set_lit_texture", "texture"), &VRMMToonMaterial::set_lit_texture);
	ClassDB::bind_method(D_METHOD("get_lit_texture"), &VRMMToonMaterial::get_lit_texture);

	ClassDB::bind_method(D_METHOD("set_shade_color", "color"), &VRMMToonMaterial::set_shade_color);
	ClassDB::bind_method(D_METHOD("get_shade_color"), &VRMMToonMaterial::get_shade_color);
	ClassDB::bind_method(D_METHOD("set_shade_texture", "texture"), &VRMMToonMaterial::set_shade_texture);
	ClassDB::bind_method(D_METHOD("get_shade_texture"), &VRMMToonMaterial::get_shade_texture);

	ClassDB::bind_method(D_METHOD("set_normal_texture", "texture"), &VRMMToonMaterial::set_normal_texture);
	ClassDB::bind_method(D_METHOD("get_normal_texture"), &VRMMToonMaterial::get_normal_texture);
	ClassDB::bind_method(D_METHOD("set_normal_scale", "scale"), &VRMMToonMaterial::set_normal_scale);
	ClassDB::bind_method(D_METHOD("get_normal_scale"), &VRMMToonMaterial::get_normal_scale);

	ClassDB::bind_method(D_METHOD("set_shading_shift", "shift"), &VRMMToonMaterial::set_shading_shift);
	ClassDB::bind_method(D_METHOD("get_shading_shift"), &VRMMToonMaterial::get_shading_shift);
	ClassDB::bind_method(D_METHOD("set_shading_toony", "toony"), &VRMMToonMaterial::set_shading_toony);
	ClassDB::bind_method(D_METHOD("get_shading_toony"), &VRMMToonMaterial::get_shading_toony);
	ClassDB::bind_method(D_METHOD("set_shading_shift_texture", "texture"), &VRMMToonMaterial::set_shading_shift_texture);
	ClassDB::bind_method(D_METHOD("get_shading_shift_texture"), &VRMMToonMaterial::get_shading_shift_texture);
	ClassDB::bind_method(D_METHOD("set_shading_shift_texture_scale", "scale"), &VRMMToonMaterial::set_shading_shift_texture_scale);
	ClassDB::bind_method(D_METHOD("get_shading_shift_texture_scale"), &VRMMToonMaterial::get_shading_shift_texture_scale);

	ClassDB::bind_method(D_METHOD("set_gi_equalization", "gi"), &VRMMToonMaterial::set_gi_equalization);
	ClassDB::bind_method(D_METHOD("get_gi_equalization"), &VRMMToonMaterial::get_gi_equalization);

	ClassDB::bind_method(D_METHOD("set_emission_color", "color"), &VRMMToonMaterial::set_emission_color);
	ClassDB::bind_method(D_METHOD("get_emission_color"), &VRMMToonMaterial::get_emission_color);
	ClassDB::bind_method(D_METHOD("set_emission_texture", "texture"), &VRMMToonMaterial::set_emission_texture);
	ClassDB::bind_method(D_METHOD("get_emission_texture"), &VRMMToonMaterial::get_emission_texture);

	ClassDB::bind_method(D_METHOD("set_matcap_texture", "texture"), &VRMMToonMaterial::set_matcap_texture);
	ClassDB::bind_method(D_METHOD("get_matcap_texture"), &VRMMToonMaterial::get_matcap_texture);

	ClassDB::bind_method(D_METHOD("set_rim_color", "color"), &VRMMToonMaterial::set_rim_color);
	ClassDB::bind_method(D_METHOD("get_rim_color"), &VRMMToonMaterial::get_rim_color);
	ClassDB::bind_method(D_METHOD("set_rim_fresnel_power", "power"), &VRMMToonMaterial::set_rim_fresnel_power);
	ClassDB::bind_method(D_METHOD("get_rim_fresnel_power"), &VRMMToonMaterial::get_rim_fresnel_power);
	ClassDB::bind_method(D_METHOD("set_rim_lift", "lift"), &VRMMToonMaterial::set_rim_lift);
	ClassDB::bind_method(D_METHOD("get_rim_lift"), &VRMMToonMaterial::get_rim_lift);
	ClassDB::bind_method(D_METHOD("set_rim_texture", "texture"), &VRMMToonMaterial::set_rim_texture);
	ClassDB::bind_method(D_METHOD("get_rim_texture"), &VRMMToonMaterial::get_rim_texture);
	ClassDB::bind_method(D_METHOD("set_rim_lighting_mix", "mix"), &VRMMToonMaterial::set_rim_lighting_mix);
	ClassDB::bind_method(D_METHOD("get_rim_lighting_mix"), &VRMMToonMaterial::get_rim_lighting_mix);

	ClassDB::bind_method(D_METHOD("set_outline_width_mode", "mode"), &VRMMToonMaterial::set_outline_width_mode);
	ClassDB::bind_method(D_METHOD("get_outline_width_mode"), &VRMMToonMaterial::get_outline_width_mode);
	ClassDB::bind_method(D_METHOD("set_outline_width", "width"), &VRMMToonMaterial::set_outline_width);
	ClassDB::bind_method(D_METHOD("get_outline_width"), &VRMMToonMaterial::get_outline_width);
	ClassDB::bind_method(D_METHOD("set_outline_width_texture", "texture"), &VRMMToonMaterial::set_outline_width_texture);
	ClassDB::bind_method(D_METHOD("get_outline_width_texture"), &VRMMToonMaterial::get_outline_width_texture);
	ClassDB::bind_method(D_METHOD("set_outline_color", "color"), &VRMMToonMaterial::set_outline_color);
	ClassDB::bind_method(D_METHOD("get_outline_color"), &VRMMToonMaterial::get_outline_color);
	ClassDB::bind_method(D_METHOD("set_outline_lighting_mix", "mix"), &VRMMToonMaterial::set_outline_lighting_mix);
	ClassDB::bind_method(D_METHOD("get_outline_lighting_mix"), &VRMMToonMaterial::get_outline_lighting_mix);

	ClassDB::bind_method(D_METHOD("set_uv_animation_mask_texture", "texture"), &VRMMToonMaterial::set_uv_animation_mask_texture);
	ClassDB::bind_method(D_METHOD("get_uv_animation_mask_texture"), &VRMMToonMaterial::get_uv_animation_mask_texture);
	ClassDB::bind_method(D_METHOD("set_uv_animation_scroll_x_speed", "speed"), &VRMMToonMaterial::set_uv_animation_scroll_x_speed);
	ClassDB::bind_method(D_METHOD("get_uv_animation_scroll_x_speed"), &VRMMToonMaterial::get_uv_animation_scroll_x_speed);
	ClassDB::bind_method(D_METHOD("set_uv_animation_scroll_y_speed", "speed"), &VRMMToonMaterial::set_uv_animation_scroll_y_speed);
	ClassDB::bind_method(D_METHOD("get_uv_animation_scroll_y_speed"), &VRMMToonMaterial::get_uv_animation_scroll_y_speed);
	ClassDB::bind_method(D_METHOD("set_uv_animation_rotation_speed", "speed"), &VRMMToonMaterial::set_uv_animation_rotation_speed);
	ClassDB::bind_method(D_METHOD("get_uv_animation_rotation_speed"), &VRMMToonMaterial::get_uv_animation_rotation_speed);

	ADD_GROUP("Transparency", "");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "transparent_mode", PROPERTY_HINT_ENUM, "Opaque,Cutout,Transparent"), "set_transparent_mode", "get_transparent_mode");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "alpha_cutoff", PROPERTY_HINT_RANGE, "0.0,1.0,0.01"), "set_alpha_cutoff", "get_alpha_cutoff");

	ADD_GROUP("Lit", "lit_");
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "lit_color"), "set_lit_color", "get_lit_color");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "lit_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_lit_texture", "get_lit_texture");

	ADD_GROUP("Shade", "shade_");
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "shade_color"), "set_shade_color", "get_shade_color");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "shade_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_shade_texture", "get_shade_texture");

	ADD_GROUP("Normal Map", "normal_");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "normal_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_normal_texture", "get_normal_texture");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "normal_scale", PROPERTY_HINT_RANGE, "-1.0,1.0,0.01"), "set_normal_scale", "get_normal_scale");

	ADD_GROUP("Shading", "shading_");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "shading_shift", PROPERTY_HINT_RANGE, "-1.0,1.0,0.01"), "set_shading_shift", "get_shading_shift");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "shading_toony", PROPERTY_HINT_RANGE, "0.0,1.0,0.01"), "set_shading_toony", "get_shading_toony");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "shading_shift_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_shading_shift_texture", "get_shading_shift_texture");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "shading_shift_texture_scale"), "set_shading_shift_texture_scale", "get_shading_shift_texture_scale");

	ADD_GROUP("GI", "gi_");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "gi_equalization", PROPERTY_HINT_RANGE, "0.0,1.0,0.01"), "set_gi_equalization", "get_gi_equalization");

	ADD_GROUP("Emission", "emission_");
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "emission_color"), "set_emission_color", "get_emission_color");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "emission_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_emission_texture", "get_emission_texture");

	ADD_GROUP("Matcap", "matcap_");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "matcap_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_matcap_texture", "get_matcap_texture");

	ADD_GROUP("Rim", "rim_");
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "rim_color"), "set_rim_color", "get_rim_color");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "rim_fresnel_power", PROPERTY_HINT_RANGE, "0.0,100.0,0.1"), "set_rim_fresnel_power", "get_rim_fresnel_power");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "rim_lift", PROPERTY_HINT_RANGE, "0.0,1.0,0.01"), "set_rim_lift", "get_rim_lift");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "rim_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_rim_texture", "get_rim_texture");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "rim_lighting_mix", PROPERTY_HINT_RANGE, "0.0,1.0,0.01"), "set_rim_lighting_mix", "get_rim_lighting_mix");

	ADD_GROUP("Outline", "outline_");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "outline_width_mode", PROPERTY_HINT_ENUM, "None,World Coordinates,Screen Coordinates"), "set_outline_width_mode", "get_outline_width_mode");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "outline_width", PROPERTY_HINT_RANGE, "0.0,0.1,0.001"), "set_outline_width", "get_outline_width");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "outline_width_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_outline_width_texture", "get_outline_width_texture");
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "outline_color"), "set_outline_color", "get_outline_color");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "outline_lighting_mix", PROPERTY_HINT_RANGE, "0.0,1.0,0.01"), "set_outline_lighting_mix", "get_outline_lighting_mix");

	ADD_GROUP("UV Animation", "uv_animation_");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "uv_animation_mask_texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_uv_animation_mask_texture", "get_uv_animation_mask_texture");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "uv_animation_scroll_x_speed"), "set_uv_animation_scroll_x_speed", "get_uv_animation_scroll_x_speed");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "uv_animation_scroll_y_speed"), "set_uv_animation_scroll_y_speed", "get_uv_animation_scroll_y_speed");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "uv_animation_rotation_speed"), "set_uv_animation_rotation_speed", "get_uv_animation_rotation_speed");

	BIND_ENUM_CONSTANT(TRANSPARENT_MODE_OPAQUE);
	BIND_ENUM_CONSTANT(TRANSPARENT_MODE_CUTOUT);
	BIND_ENUM_CONSTANT(TRANSPARENT_MODE_TRANSPARENT);

	BIND_ENUM_CONSTANT(OUTLINE_WIDTH_NONE);
	BIND_ENUM_CONSTANT(OUTLINE_WIDTH_WORLD_COORDINATES);
	BIND_ENUM_CONSTANT(OUTLINE_WIDTH_SCREEN_COORDINATES);
}

// Setters/getters that sync to shader parameters.

void VRMMToonMaterial::set_transparent_mode(TransparentMode p_mode) {
	transparent_mode = p_mode;
	_update_shader();
	set_shader_parameter("transparent_mode", (int)p_mode);
}
VRMMToonMaterial::TransparentMode VRMMToonMaterial::get_transparent_mode() const {
	return transparent_mode;
}

void VRMMToonMaterial::set_alpha_cutoff(float p_cutoff) {
	alpha_cutoff = p_cutoff;
	set_shader_parameter("alpha_cutoff", p_cutoff);
}
float VRMMToonMaterial::get_alpha_cutoff() const {
	return alpha_cutoff;
}

void VRMMToonMaterial::set_lit_color(const Color &p_color) {
	lit_color = p_color;
	set_shader_parameter("lit_color", p_color);
}
Color VRMMToonMaterial::get_lit_color() const {
	return lit_color;
}

void VRMMToonMaterial::set_lit_texture(const Ref<Texture2D> &p_texture) {
	lit_texture = p_texture;
	set_shader_parameter("lit_texture", p_texture);
}
Ref<Texture2D> VRMMToonMaterial::get_lit_texture() const {
	return lit_texture;
}

void VRMMToonMaterial::set_shade_color(const Color &p_color) {
	shade_color = p_color;
	set_shader_parameter("shade_color", p_color);
}
Color VRMMToonMaterial::get_shade_color() const {
	return shade_color;
}

void VRMMToonMaterial::set_shade_texture(const Ref<Texture2D> &p_texture) {
	shade_texture = p_texture;
	set_shader_parameter("shade_texture", p_texture);
}
Ref<Texture2D> VRMMToonMaterial::get_shade_texture() const {
	return shade_texture;
}

void VRMMToonMaterial::set_normal_texture(const Ref<Texture2D> &p_texture) {
	normal_texture = p_texture;
	set_shader_parameter("normal_map_texture", p_texture);
}
Ref<Texture2D> VRMMToonMaterial::get_normal_texture() const {
	return normal_texture;
}

void VRMMToonMaterial::set_normal_scale(float p_scale) {
	normal_scale = p_scale;
	set_shader_parameter("normal_map_scale", p_scale);
}
float VRMMToonMaterial::get_normal_scale() const {
	return normal_scale;
}

void VRMMToonMaterial::set_shading_shift(float p_shift) {
	shading_shift = p_shift;
	set_shader_parameter("shading_shift", p_shift);
}
float VRMMToonMaterial::get_shading_shift() const {
	return shading_shift;
}

void VRMMToonMaterial::set_shading_toony(float p_toony) {
	shading_toony = p_toony;
	set_shader_parameter("shading_toony", p_toony);
}
float VRMMToonMaterial::get_shading_toony() const {
	return shading_toony;
}

void VRMMToonMaterial::set_shading_shift_texture(const Ref<Texture2D> &p_texture) {
	shading_shift_texture = p_texture;
	set_shader_parameter("shading_shift_texture", p_texture);
}
Ref<Texture2D> VRMMToonMaterial::get_shading_shift_texture() const {
	return shading_shift_texture;
}

void VRMMToonMaterial::set_shading_shift_texture_scale(float p_scale) {
	shading_shift_texture_scale = p_scale;
	set_shader_parameter("shading_shift_texture_scale", p_scale);
}
float VRMMToonMaterial::get_shading_shift_texture_scale() const {
	return shading_shift_texture_scale;
}

void VRMMToonMaterial::set_gi_equalization(float p_gi) {
	gi_equalization = p_gi;
	set_shader_parameter("gi_equalization", p_gi);
}
float VRMMToonMaterial::get_gi_equalization() const {
	return gi_equalization;
}

void VRMMToonMaterial::set_emission_color(const Color &p_color) {
	emission_color = p_color;
	set_shader_parameter("emission_color", p_color);
}
Color VRMMToonMaterial::get_emission_color() const {
	return emission_color;
}

void VRMMToonMaterial::set_emission_texture(const Ref<Texture2D> &p_texture) {
	emission_texture = p_texture;
	set_shader_parameter("emission_texture", p_texture);
}
Ref<Texture2D> VRMMToonMaterial::get_emission_texture() const {
	return emission_texture;
}

void VRMMToonMaterial::set_matcap_texture(const Ref<Texture2D> &p_texture) {
	matcap_texture = p_texture;
	set_shader_parameter("matcap_texture", p_texture);
}
Ref<Texture2D> VRMMToonMaterial::get_matcap_texture() const {
	return matcap_texture;
}

void VRMMToonMaterial::set_rim_color(const Color &p_color) {
	rim_color = p_color;
	set_shader_parameter("rim_color", p_color);
}
Color VRMMToonMaterial::get_rim_color() const {
	return rim_color;
}

void VRMMToonMaterial::set_rim_fresnel_power(float p_power) {
	rim_fresnel_power = p_power;
	set_shader_parameter("rim_fresnel_power", p_power);
}
float VRMMToonMaterial::get_rim_fresnel_power() const {
	return rim_fresnel_power;
}

void VRMMToonMaterial::set_rim_lift(float p_lift) {
	rim_lift = p_lift;
	set_shader_parameter("rim_lift", p_lift);
}
float VRMMToonMaterial::get_rim_lift() const {
	return rim_lift;
}

void VRMMToonMaterial::set_rim_texture(const Ref<Texture2D> &p_texture) {
	rim_texture = p_texture;
	set_shader_parameter("rim_texture", p_texture);
}
Ref<Texture2D> VRMMToonMaterial::get_rim_texture() const {
	return rim_texture;
}

void VRMMToonMaterial::set_rim_lighting_mix(float p_mix) {
	rim_lighting_mix = p_mix;
	set_shader_parameter("rim_lighting_mix", p_mix);
}
float VRMMToonMaterial::get_rim_lighting_mix() const {
	return rim_lighting_mix;
}

void VRMMToonMaterial::set_outline_width_mode(OutlineWidthMode p_mode) {
	outline_width_mode = p_mode;
}
VRMMToonMaterial::OutlineWidthMode VRMMToonMaterial::get_outline_width_mode() const {
	return outline_width_mode;
}

void VRMMToonMaterial::set_outline_width(float p_width) {
	outline_width = p_width;
}
float VRMMToonMaterial::get_outline_width() const {
	return outline_width;
}

void VRMMToonMaterial::set_outline_width_texture(const Ref<Texture2D> &p_texture) {
	outline_width_texture = p_texture;
}
Ref<Texture2D> VRMMToonMaterial::get_outline_width_texture() const {
	return outline_width_texture;
}

void VRMMToonMaterial::set_outline_color(const Color &p_color) {
	outline_color = p_color;
}
Color VRMMToonMaterial::get_outline_color() const {
	return outline_color;
}

void VRMMToonMaterial::set_outline_lighting_mix(float p_mix) {
	outline_lighting_mix = p_mix;
}
float VRMMToonMaterial::get_outline_lighting_mix() const {
	return outline_lighting_mix;
}

void VRMMToonMaterial::set_uv_animation_mask_texture(const Ref<Texture2D> &p_texture) {
	uv_animation_mask_texture = p_texture;
	set_shader_parameter("uv_animation_mask_texture", p_texture);
}
Ref<Texture2D> VRMMToonMaterial::get_uv_animation_mask_texture() const {
	return uv_animation_mask_texture;
}

void VRMMToonMaterial::set_uv_animation_scroll_x_speed(float p_speed) {
	uv_animation_scroll_x_speed = p_speed;
	set_shader_parameter("uv_animation_scroll_x_speed", p_speed);
}
float VRMMToonMaterial::get_uv_animation_scroll_x_speed() const {
	return uv_animation_scroll_x_speed;
}

void VRMMToonMaterial::set_uv_animation_scroll_y_speed(float p_speed) {
	uv_animation_scroll_y_speed = p_speed;
	set_shader_parameter("uv_animation_scroll_y_speed", p_speed);
}
float VRMMToonMaterial::get_uv_animation_scroll_y_speed() const {
	return uv_animation_scroll_y_speed;
}

void VRMMToonMaterial::set_uv_animation_rotation_speed(float p_speed) {
	uv_animation_rotation_speed = p_speed;
	set_shader_parameter("uv_animation_rotation_speed", p_speed);
}
float VRMMToonMaterial::get_uv_animation_rotation_speed() const {
	return uv_animation_rotation_speed;
}
