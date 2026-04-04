/**************************************************************************/
/*  vrm_top_level.cpp                                                     */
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

#include "vrm_top_level.h"

#include "scene/3d/mesh_instance_3d.h"

void VRMTopLevel::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_vrm_meta", "meta"), &VRMTopLevel::set_vrm_meta);
	ClassDB::bind_method(D_METHOD("get_vrm_meta"), &VRMTopLevel::get_vrm_meta);

	ClassDB::bind_method(D_METHOD("set_vrm_humanoid", "humanoid"), &VRMTopLevel::set_vrm_humanoid);
	ClassDB::bind_method(D_METHOD("get_vrm_humanoid"), &VRMTopLevel::get_vrm_humanoid);

	ClassDB::bind_method(D_METHOD("set_expressions", "expressions"), &VRMTopLevel::set_expressions);
	ClassDB::bind_method(D_METHOD("get_expressions"), &VRMTopLevel::get_expressions);

	ClassDB::bind_method(D_METHOD("add_expression", "name", "expression"), &VRMTopLevel::add_expression);
	ClassDB::bind_method(D_METHOD("get_expression", "name"), &VRMTopLevel::get_expression);
	ClassDB::bind_method(D_METHOD("has_expression", "name"), &VRMTopLevel::has_expression);
	ClassDB::bind_method(D_METHOD("get_expression_names"), &VRMTopLevel::get_expression_names);

	ClassDB::bind_method(D_METHOD("set_expression_weight", "name", "weight"), &VRMTopLevel::set_expression_weight);
	ClassDB::bind_method(D_METHOD("get_expression_weight", "name"), &VRMTopLevel::get_expression_weight);
	ClassDB::bind_method(D_METHOD("apply_expressions"), &VRMTopLevel::apply_expressions);

	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "vrm_meta", PROPERTY_HINT_RESOURCE_TYPE, "VRMMeta"), "set_vrm_meta", "get_vrm_meta");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "vrm_humanoid", PROPERTY_HINT_RESOURCE_TYPE, "VRMHumanoid"), "set_vrm_humanoid", "get_vrm_humanoid");
	ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "expressions"), "set_expressions", "get_expressions");
}

void VRMTopLevel::set_vrm_meta(const Ref<VRMMeta> &p_meta) {
	vrm_meta = p_meta;
}
Ref<VRMMeta> VRMTopLevel::get_vrm_meta() const {
	return vrm_meta;
}

void VRMTopLevel::set_vrm_humanoid(const Ref<VRMHumanoid> &p_humanoid) {
	vrm_humanoid = p_humanoid;
}
Ref<VRMHumanoid> VRMTopLevel::get_vrm_humanoid() const {
	return vrm_humanoid;
}

void VRMTopLevel::set_expressions(const Dictionary &p_expressions) {
	expressions = p_expressions;
}
Dictionary VRMTopLevel::get_expressions() const {
	return expressions;
}

void VRMTopLevel::add_expression(const StringName &p_name, const Ref<VRMExpression> &p_expression) {
	expressions[p_name] = p_expression;
	expression_weights[p_name] = 0.0f;
}

Ref<VRMExpression> VRMTopLevel::get_expression(const StringName &p_name) const {
	if (expressions.has(p_name)) {
		return expressions[p_name];
	}
	return Ref<VRMExpression>();
}

bool VRMTopLevel::has_expression(const StringName &p_name) const {
	return expressions.has(p_name);
}

PackedStringArray VRMTopLevel::get_expression_names() const {
	PackedStringArray result;
	LocalVector<Variant> keys = expressions.get_key_list();
	for (const Variant &key : keys) {
		result.push_back(key);
	}
	return result;
}

void VRMTopLevel::set_expression_weight(const StringName &p_name, float p_weight) {
	expression_weights[p_name] = p_weight;
}

float VRMTopLevel::get_expression_weight(const StringName &p_name) const {
	if (expression_weights.has(p_name)) {
		return expression_weights[p_name];
	}
	return 0.0f;
}

void VRMTopLevel::apply_expressions() {
	LocalVector<Variant> keys = expressions.get_key_list();
	for (const Variant &key : keys) {
		StringName expr_name = key;
		if (!expression_weights.has(expr_name)) {
			continue;
		}
		float weight = expression_weights[expr_name];
		Ref<VRMExpression> expr = expressions[expr_name];
		if (expr.is_null()) {
			continue;
		}
		if (expr->get_is_binary()) {
			weight = weight > 0.5f ? 1.0f : 0.0f;
		}

		Array morph_binds = expr->get_morph_target_binds();
		for (int i = 0; i < morph_binds.size(); i++) {
			Dictionary bind = morph_binds[i];
			NodePath node_path = bind["node"];
			int index = bind["index"];
			float bind_weight = bind["weight"];

			Node *n = get_node_or_null(node_path);
			MeshInstance3D *mesh_inst = Object::cast_to<MeshInstance3D>(n);
			if (mesh_inst) {
				mesh_inst->set_blend_shape_value(index, weight * bind_weight);
			}
		}
	}
}
