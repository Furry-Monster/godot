/**************************************************************************/
/*  vrm_mtoon_material.h                                                  */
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

#pragma once

#include "scene/resources/material.h"

class VRMMToonMaterial : public ShaderMaterial {
	GDCLASS(VRMMToonMaterial, ShaderMaterial);

public:
	enum TransparentMode {
		TRANSPARENT_MODE_OPAQUE,
		TRANSPARENT_MODE_CUTOUT,
		TRANSPARENT_MODE_TRANSPARENT,
	};

	enum OutlineWidthMode {
		OUTLINE_WIDTH_NONE,
		OUTLINE_WIDTH_WORLD_COORDINATES,
		OUTLINE_WIDTH_SCREEN_COORDINATES,
	};

private:
	static Ref<Shader> mtoon_shader;
	static Ref<Shader> mtoon_shader_transparent;

	static void _create_shaders();

	TransparentMode transparent_mode = TRANSPARENT_MODE_OPAQUE;
	float alpha_cutoff = 0.5f;

	Color lit_color = Color(1, 1, 1, 1);
	Ref<Texture2D> lit_texture;

	Color shade_color = Color(0.9f, 0.9f, 0.9f, 1);
	Ref<Texture2D> shade_texture;

	Ref<Texture2D> normal_texture;
	float normal_scale = 1.0f;

	float shading_shift = 0.0f;
	float shading_toony = 0.9f;
	Ref<Texture2D> shading_shift_texture;
	float shading_shift_texture_scale = 1.0f;

	float gi_equalization = 0.9f;

	Color emission_color = Color(0, 0, 0, 1);
	Ref<Texture2D> emission_texture;

	Ref<Texture2D> matcap_texture;

	Color rim_color = Color(0, 0, 0, 1);
	float rim_fresnel_power = 1.0f;
	float rim_lift = 0.0f;
	Ref<Texture2D> rim_texture;
	float rim_lighting_mix = 0.0f;

	OutlineWidthMode outline_width_mode = OUTLINE_WIDTH_NONE;
	float outline_width = 0.0f;
	Ref<Texture2D> outline_width_texture;
	Color outline_color = Color(0, 0, 0, 1);
	float outline_lighting_mix = 1.0f;

	Ref<Texture2D> uv_animation_mask_texture;
	float uv_animation_scroll_x_speed = 0.0f;
	float uv_animation_scroll_y_speed = 0.0f;
	float uv_animation_rotation_speed = 0.0f;

	void _update_shader();
	void _sync_parameters();

protected:
	static void _bind_methods();

public:
	static String get_mtoon_shader_code(bool p_transparent);

	void set_transparent_mode(TransparentMode p_mode);
	TransparentMode get_transparent_mode() const;

	void set_alpha_cutoff(float p_cutoff);
	float get_alpha_cutoff() const;

	void set_lit_color(const Color &p_color);
	Color get_lit_color() const;
	void set_lit_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_lit_texture() const;

	void set_shade_color(const Color &p_color);
	Color get_shade_color() const;
	void set_shade_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_shade_texture() const;

	void set_normal_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_normal_texture() const;
	void set_normal_scale(float p_scale);
	float get_normal_scale() const;

	void set_shading_shift(float p_shift);
	float get_shading_shift() const;
	void set_shading_toony(float p_toony);
	float get_shading_toony() const;
	void set_shading_shift_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_shading_shift_texture() const;
	void set_shading_shift_texture_scale(float p_scale);
	float get_shading_shift_texture_scale() const;

	void set_gi_equalization(float p_gi);
	float get_gi_equalization() const;

	void set_emission_color(const Color &p_color);
	Color get_emission_color() const;
	void set_emission_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_emission_texture() const;

	void set_matcap_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_matcap_texture() const;

	void set_rim_color(const Color &p_color);
	Color get_rim_color() const;
	void set_rim_fresnel_power(float p_power);
	float get_rim_fresnel_power() const;
	void set_rim_lift(float p_lift);
	float get_rim_lift() const;
	void set_rim_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_rim_texture() const;
	void set_rim_lighting_mix(float p_mix);
	float get_rim_lighting_mix() const;

	void set_outline_width_mode(OutlineWidthMode p_mode);
	OutlineWidthMode get_outline_width_mode() const;
	void set_outline_width(float p_width);
	float get_outline_width() const;
	void set_outline_width_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_outline_width_texture() const;
	void set_outline_color(const Color &p_color);
	Color get_outline_color() const;
	void set_outline_lighting_mix(float p_mix);
	float get_outline_lighting_mix() const;

	void set_uv_animation_mask_texture(const Ref<Texture2D> &p_texture);
	Ref<Texture2D> get_uv_animation_mask_texture() const;
	void set_uv_animation_scroll_x_speed(float p_speed);
	float get_uv_animation_scroll_x_speed() const;
	void set_uv_animation_scroll_y_speed(float p_speed);
	float get_uv_animation_scroll_y_speed() const;
	void set_uv_animation_rotation_speed(float p_speed);
	float get_uv_animation_rotation_speed() const;

	VRMMToonMaterial();
};

VARIANT_ENUM_CAST(VRMMToonMaterial::TransparentMode);
VARIANT_ENUM_CAST(VRMMToonMaterial::OutlineWidthMode);
