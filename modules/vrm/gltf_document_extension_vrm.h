/**************************************************************************/
/*  gltf_document_extension_vrm.h                                         */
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

#include "modules/gltf/extensions/gltf_document_extension.h"

class VRMTopLevel;

class GLTFDocumentExtensionVRM : public GLTFDocumentExtension {
	GDCLASS(GLTFDocumentExtensionVRM, GLTFDocumentExtension);

protected:
	static void _bind_methods();

private:
	void _parse_vrm_meta(Ref<GLTFState> p_state, const Dictionary &p_vrm_ext);
	void _parse_vrm_humanoid(Ref<GLTFState> p_state, const Dictionary &p_vrm_ext);
	void _parse_vrm_expressions(Ref<GLTFState> p_state, const Dictionary &p_vrm_ext);

	void _setup_spring_bones(Ref<GLTFState> p_state, Node *p_root);
	void _setup_node_constraints(Ref<GLTFState> p_state, Node *p_root);
	void _setup_mtoon_materials(Ref<GLTFState> p_state, Node *p_root);
	void _setup_expressions(Ref<GLTFState> p_state, Node *p_root, VRMTopLevel *p_vrm_top);

	Node *_find_skeleton_node(Node *p_root) const;
	Skeleton3D *_find_skeleton3d(Node *p_root) const;

	static void _set_owner_recursive(Node *p_node, Node *p_owner);
	static void _apply_materials_recursive(Node *p_node, Ref<GLTFState> p_state);

public:
	Error import_preflight(Ref<GLTFState> p_state, Vector<String> p_extensions) override;
	Vector<String> get_supported_extensions() override;
	Error import_post_parse(Ref<GLTFState> p_state) override;
	Error import_post(Ref<GLTFState> p_state, Node *p_node) override;
};
