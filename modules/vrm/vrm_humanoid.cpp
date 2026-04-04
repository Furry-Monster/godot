/**************************************************************************/
/*  vrm_humanoid.cpp                                                      */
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

#include "vrm_humanoid.h"

#include "scene/3d/skeleton_3d.h"

void VRMHumanoid::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_bone_mapping", "mapping"), &VRMHumanoid::set_bone_mapping);
	ClassDB::bind_method(D_METHOD("get_bone_mapping"), &VRMHumanoid::get_bone_mapping);

	ClassDB::bind_method(D_METHOD("set_bone", "vrm_bone", "skeleton_bone"), &VRMHumanoid::set_bone);
	ClassDB::bind_method(D_METHOD("get_bone", "vrm_bone"), &VRMHumanoid::get_bone);
	ClassDB::bind_method(D_METHOD("has_bone", "vrm_bone"), &VRMHumanoid::has_bone);

	ClassDB::bind_method(D_METHOD("get_bone_index", "skeleton", "vrm_bone"), &VRMHumanoid::get_bone_index);
	ClassDB::bind_method(D_METHOD("get_mapped_bones"), &VRMHumanoid::get_mapped_bones);

	ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "bone_mapping"), "set_bone_mapping", "get_bone_mapping");
}

void VRMHumanoid::set_bone_mapping(const Dictionary &p_mapping) {
	bone_mapping = p_mapping;
}

Dictionary VRMHumanoid::get_bone_mapping() const {
	return bone_mapping;
}

void VRMHumanoid::set_bone(const StringName &p_vrm_bone, const String &p_skeleton_bone) {
	bone_mapping[p_vrm_bone] = p_skeleton_bone;
}

String VRMHumanoid::get_bone(const StringName &p_vrm_bone) const {
	if (bone_mapping.has(p_vrm_bone)) {
		return bone_mapping[p_vrm_bone];
	}
	return String();
}

bool VRMHumanoid::has_bone(const StringName &p_vrm_bone) const {
	return bone_mapping.has(p_vrm_bone);
}

int VRMHumanoid::get_bone_index(Skeleton3D *p_skeleton, const StringName &p_vrm_bone) const {
	ERR_FAIL_NULL_V(p_skeleton, -1);
	if (!bone_mapping.has(p_vrm_bone)) {
		return -1;
	}
	String skel_bone_name = bone_mapping[p_vrm_bone];
	return p_skeleton->find_bone(skel_bone_name);
}

PackedStringArray VRMHumanoid::get_mapped_bones() const {
	PackedStringArray result;
	LocalVector<Variant> keys = bone_mapping.get_key_list();
	for (const Variant &key : keys) {
		result.push_back(key);
	}
	return result;
}
