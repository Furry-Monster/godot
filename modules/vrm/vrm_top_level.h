/**************************************************************************/
/*  vrm_top_level.h                                                       */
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

#include "vrm_expression.h"
#include "vrm_humanoid.h"
#include "vrm_meta.h"

#include "scene/3d/node_3d.h"

class MeshInstance3D;

class VRMTopLevel : public Node3D {
	GDCLASS(VRMTopLevel, Node3D);

private:
	Ref<VRMMeta> vrm_meta;
	Ref<VRMHumanoid> vrm_humanoid;
	Dictionary expressions; // StringName -> Ref<VRMExpression>
	Dictionary expression_weights; // StringName -> float

protected:
	static void _bind_methods();

public:
	void set_vrm_meta(const Ref<VRMMeta> &p_meta);
	Ref<VRMMeta> get_vrm_meta() const;

	void set_vrm_humanoid(const Ref<VRMHumanoid> &p_humanoid);
	Ref<VRMHumanoid> get_vrm_humanoid() const;

	void set_expressions(const Dictionary &p_expressions);
	Dictionary get_expressions() const;

	void add_expression(const StringName &p_name, const Ref<VRMExpression> &p_expression);
	Ref<VRMExpression> get_expression(const StringName &p_name) const;
	bool has_expression(const StringName &p_name) const;
	PackedStringArray get_expression_names() const;

	void set_expression_weight(const StringName &p_name, float p_weight);
	float get_expression_weight(const StringName &p_name) const;
	void apply_expressions();
};
