/**************************************************************************/
/*  vrm_expression.h                                                      */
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

#include "core/io/resource.h"

class VRMExpression : public Resource {
	GDCLASS(VRMExpression, Resource);

public:
	enum OverrideType {
		OVERRIDE_NONE,
		OVERRIDE_BLOCK,
		OVERRIDE_BLEND,
	};

	struct MorphTargetBind {
		NodePath node;
		int index = 0;
		float weight = 1.0f;
	};

	struct MaterialColorBind {
		int material_index = 0;
		String property_name;
		Color target_value;
	};

	struct TextureTransformBind {
		int material_index = 0;
		Vector2 offset;
		Vector2 scale = Vector2(1, 1);
	};

private:
	String expression_name;
	bool is_binary = false;

	OverrideType override_blink = OVERRIDE_NONE;
	OverrideType override_look_at = OVERRIDE_NONE;
	OverrideType override_mouth = OVERRIDE_NONE;

	Array morph_target_binds;
	Array material_color_binds;
	Array texture_transform_binds;

protected:
	static void _bind_methods();

public:
	void set_expression_name(const String &p_name);
	String get_expression_name() const;

	void set_is_binary(bool p_binary);
	bool get_is_binary() const;

	void set_override_blink(OverrideType p_type);
	OverrideType get_override_blink() const;

	void set_override_look_at(OverrideType p_type);
	OverrideType get_override_look_at() const;

	void set_override_mouth(OverrideType p_type);
	OverrideType get_override_mouth() const;

	void set_morph_target_binds(const Array &p_binds);
	Array get_morph_target_binds() const;

	void add_morph_target_bind(const NodePath &p_node, int p_index, float p_weight);

	void set_material_color_binds(const Array &p_binds);
	Array get_material_color_binds() const;

	void add_material_color_bind(int p_material_index, const String &p_property, const Color &p_value);

	void set_texture_transform_binds(const Array &p_binds);
	Array get_texture_transform_binds() const;

	void add_texture_transform_bind(int p_material_index, const Vector2 &p_offset, const Vector2 &p_scale);
};

VARIANT_ENUM_CAST(VRMExpression::OverrideType);
