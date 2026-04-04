/**************************************************************************/
/*  vrm_expression.cpp                                                    */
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

#include "vrm_expression.h"

void VRMExpression::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_expression_name", "name"), &VRMExpression::set_expression_name);
	ClassDB::bind_method(D_METHOD("get_expression_name"), &VRMExpression::get_expression_name);

	ClassDB::bind_method(D_METHOD("set_is_binary", "binary"), &VRMExpression::set_is_binary);
	ClassDB::bind_method(D_METHOD("get_is_binary"), &VRMExpression::get_is_binary);

	ClassDB::bind_method(D_METHOD("set_override_blink", "type"), &VRMExpression::set_override_blink);
	ClassDB::bind_method(D_METHOD("get_override_blink"), &VRMExpression::get_override_blink);

	ClassDB::bind_method(D_METHOD("set_override_look_at", "type"), &VRMExpression::set_override_look_at);
	ClassDB::bind_method(D_METHOD("get_override_look_at"), &VRMExpression::get_override_look_at);

	ClassDB::bind_method(D_METHOD("set_override_mouth", "type"), &VRMExpression::set_override_mouth);
	ClassDB::bind_method(D_METHOD("get_override_mouth"), &VRMExpression::get_override_mouth);

	ClassDB::bind_method(D_METHOD("set_morph_target_binds", "binds"), &VRMExpression::set_morph_target_binds);
	ClassDB::bind_method(D_METHOD("get_morph_target_binds"), &VRMExpression::get_morph_target_binds);

	ClassDB::bind_method(D_METHOD("add_morph_target_bind", "node", "index", "weight"), &VRMExpression::add_morph_target_bind);

	ClassDB::bind_method(D_METHOD("set_material_color_binds", "binds"), &VRMExpression::set_material_color_binds);
	ClassDB::bind_method(D_METHOD("get_material_color_binds"), &VRMExpression::get_material_color_binds);

	ClassDB::bind_method(D_METHOD("add_material_color_bind", "material_index", "property", "value"), &VRMExpression::add_material_color_bind);

	ClassDB::bind_method(D_METHOD("set_texture_transform_binds", "binds"), &VRMExpression::set_texture_transform_binds);
	ClassDB::bind_method(D_METHOD("get_texture_transform_binds"), &VRMExpression::get_texture_transform_binds);

	ClassDB::bind_method(D_METHOD("add_texture_transform_bind", "material_index", "offset", "scale"), &VRMExpression::add_texture_transform_bind);

	ADD_PROPERTY(PropertyInfo(Variant::STRING, "expression_name"), "set_expression_name", "get_expression_name");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "is_binary"), "set_is_binary", "get_is_binary");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "override_blink", PROPERTY_HINT_ENUM, "None,Block,Blend"), "set_override_blink", "get_override_blink");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "override_look_at", PROPERTY_HINT_ENUM, "None,Block,Blend"), "set_override_look_at", "get_override_look_at");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "override_mouth", PROPERTY_HINT_ENUM, "None,Block,Blend"), "set_override_mouth", "get_override_mouth");
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "morph_target_binds", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT), "set_morph_target_binds", "get_morph_target_binds");
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "material_color_binds", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT), "set_material_color_binds", "get_material_color_binds");
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "texture_transform_binds", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT), "set_texture_transform_binds", "get_texture_transform_binds");

	BIND_ENUM_CONSTANT(OVERRIDE_NONE);
	BIND_ENUM_CONSTANT(OVERRIDE_BLOCK);
	BIND_ENUM_CONSTANT(OVERRIDE_BLEND);
}

void VRMExpression::set_expression_name(const String &p_name) {
	expression_name = p_name;
}
String VRMExpression::get_expression_name() const {
	return expression_name;
}

void VRMExpression::set_is_binary(bool p_binary) {
	is_binary = p_binary;
}
bool VRMExpression::get_is_binary() const {
	return is_binary;
}

void VRMExpression::set_override_blink(OverrideType p_type) {
	override_blink = p_type;
}
VRMExpression::OverrideType VRMExpression::get_override_blink() const {
	return override_blink;
}

void VRMExpression::set_override_look_at(OverrideType p_type) {
	override_look_at = p_type;
}
VRMExpression::OverrideType VRMExpression::get_override_look_at() const {
	return override_look_at;
}

void VRMExpression::set_override_mouth(OverrideType p_type) {
	override_mouth = p_type;
}
VRMExpression::OverrideType VRMExpression::get_override_mouth() const {
	return override_mouth;
}

void VRMExpression::set_morph_target_binds(const Array &p_binds) {
	morph_target_binds = p_binds;
}
Array VRMExpression::get_morph_target_binds() const {
	return morph_target_binds;
}

void VRMExpression::add_morph_target_bind(const NodePath &p_node, int p_index, float p_weight) {
	Dictionary bind;
	bind["node"] = p_node;
	bind["index"] = p_index;
	bind["weight"] = p_weight;
	morph_target_binds.push_back(bind);
}

void VRMExpression::set_material_color_binds(const Array &p_binds) {
	material_color_binds = p_binds;
}
Array VRMExpression::get_material_color_binds() const {
	return material_color_binds;
}

void VRMExpression::add_material_color_bind(int p_material_index, const String &p_property, const Color &p_value) {
	Dictionary bind;
	bind["material_index"] = p_material_index;
	bind["property"] = p_property;
	bind["target_value"] = p_value;
	material_color_binds.push_back(bind);
}

void VRMExpression::set_texture_transform_binds(const Array &p_binds) {
	texture_transform_binds = p_binds;
}
Array VRMExpression::get_texture_transform_binds() const {
	return texture_transform_binds;
}

void VRMExpression::add_texture_transform_bind(int p_material_index, const Vector2 &p_offset, const Vector2 &p_scale) {
	Dictionary bind;
	bind["material_index"] = p_material_index;
	bind["offset"] = p_offset;
	bind["scale"] = p_scale;
	texture_transform_binds.push_back(bind);
}
