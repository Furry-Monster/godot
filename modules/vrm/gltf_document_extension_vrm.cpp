/**************************************************************************/
/*  gltf_document_extension_vrm.cpp                                       */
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

#include "gltf_document_extension_vrm.h"

#include "vrm_constants.h"
#include "vrm_expression.h"
#include "vrm_humanoid.h"
#include "vrm_meta.h"
#include "vrm_mtoon_material.h"
#include "vrm_top_level.h"

#include "modules/gltf/gltf_document.h"
#include "modules/gltf/gltf_state.h"
#include "modules/gltf/structures/gltf_node.h"

#include "scene/3d/bone_constraint_3d.h"
#include "scene/3d/look_at_modifier_3d.h"
#include "scene/3d/mesh_instance_3d.h"
#include "scene/3d/skeleton_3d.h"
#include "scene/3d/spring_bone_collision_3d.h"
#include "scene/3d/spring_bone_simulator_3d.h"

void GLTFDocumentExtensionVRM::_bind_methods() {
}

Error GLTFDocumentExtensionVRM::import_preflight(Ref<GLTFState> p_state, Vector<String> p_extensions) {
	if (!p_extensions.has(VRM_EXT_VRM)) {
		return ERR_SKIP;
	}
	return OK;
}

Vector<String> GLTFDocumentExtensionVRM::get_supported_extensions() {
	Vector<String> ret;
	ret.push_back(VRM_EXT_VRM);
	ret.push_back(VRM_EXT_SPRING_BONE);
	ret.push_back(VRM_EXT_NODE_CONSTRAINT);
	ret.push_back(VRM_EXT_MATERIALS_MTOON);
	return ret;
}

// ---- Parse helpers (called in import_post_parse) ----

void GLTFDocumentExtensionVRM::_parse_vrm_meta(Ref<GLTFState> p_state, const Dictionary &p_vrm_ext) {
	Ref<VRMMeta> meta;
	meta.instantiate();

	if (p_vrm_ext.has("specVersion")) {
		meta->set_spec_version(p_vrm_ext["specVersion"]);
	}

	if (p_vrm_ext.has("meta")) {
		const Dictionary &m = p_vrm_ext["meta"];
		if (m.has("name")) {
			meta->set_vrm_name(m["name"]);
		}
		if (m.has("version")) {
			meta->set_version(m["version"]);
		}
		if (m.has("authors")) {
			Array arr = m["authors"];
			Vector<String> authors;
			for (int i = 0; i < arr.size(); i++) {
				authors.push_back(arr[i]);
			}
			meta->set_authors(authors);
		}
		if (m.has("copyrightInformation")) {
			meta->set_copyright_information(m["copyrightInformation"]);
		}
		if (m.has("contactInformation")) {
			meta->set_contact_information(m["contactInformation"]);
		}
		if (m.has("references")) {
			Array arr = m["references"];
			Vector<String> refs;
			for (int i = 0; i < arr.size(); i++) {
				refs.push_back(arr[i]);
			}
			meta->set_references(refs);
		}
		if (m.has("thirdPartyLicenses")) {
			meta->set_third_party_licenses(m["thirdPartyLicenses"]);
		}
		if (m.has("otherLicenseUrl")) {
			meta->set_other_license_url(m["otherLicenseUrl"]);
		}
		if (m.has("thumbnailImage")) {
			int img_idx = m["thumbnailImage"];
			TypedArray<Texture2D> images = p_state->get_images();
			if (img_idx >= 0 && img_idx < images.size()) {
				meta->set_thumbnail_image(images[img_idx]);
			}
		}

		// License fields.
		if (m.has("avatarPermission")) {
			String perm = m["avatarPermission"];
			if (perm == "onlySeparatelyLicensedPerson") {
				meta->set_avatar_permission(VRMMeta::AVATAR_PERMISSION_ONLY_SEPARATELY_LICENSED_PERSON);
			} else if (perm == "everyone") {
				meta->set_avatar_permission(VRMMeta::AVATAR_PERMISSION_EVERYONE);
			} else {
				meta->set_avatar_permission(VRMMeta::AVATAR_PERMISSION_ONLY_AUTHOR);
			}
		}
		if (m.has("allowExcessivelyViolentUsage")) {
			meta->set_allow_excessively_violent_usage(m["allowExcessivelyViolentUsage"]);
		}
		if (m.has("allowExcessivelySexualUsage")) {
			meta->set_allow_excessively_sexual_usage(m["allowExcessivelySexualUsage"]);
		}
		if (m.has("commercialUsage")) {
			String usage = m["commercialUsage"];
			if (usage == "personalProfit") {
				meta->set_commercial_usage(VRMMeta::COMMERCIAL_USAGE_PERSONAL_PROFIT);
			} else if (usage == "corporation") {
				meta->set_commercial_usage(VRMMeta::COMMERCIAL_USAGE_CORPORATION);
			} else {
				meta->set_commercial_usage(VRMMeta::COMMERCIAL_USAGE_PERSONAL_NON_PROFIT);
			}
		}
		if (m.has("allowPoliticalOrReligiousUsage")) {
			meta->set_allow_political_or_religious_usage(m["allowPoliticalOrReligiousUsage"]);
		}
		if (m.has("allowAntisocialOrHateUsage")) {
			meta->set_allow_antisocial_or_hate_usage(m["allowAntisocialOrHateUsage"]);
		}
		if (m.has("creditNotation")) {
			String cn = m["creditNotation"];
			if (cn == "unnecessary") {
				meta->set_credit_notation(VRMMeta::CREDIT_NOTATION_UNNECESSARY);
			} else {
				meta->set_credit_notation(VRMMeta::CREDIT_NOTATION_REQUIRED);
			}
		}
		if (m.has("modification")) {
			String mod = m["modification"];
			if (mod == "allowModification") {
				meta->set_modification(VRMMeta::MODIFICATION_ALLOW_MODIFICATION);
			} else if (mod == "allowModificationRedistribution") {
				meta->set_modification(VRMMeta::MODIFICATION_ALLOW_MODIFICATION_REDISTRIBUTION);
			} else {
				meta->set_modification(VRMMeta::MODIFICATION_PROHIBITED);
			}
		}
	}

	p_state->set_additional_data("vrm_meta", meta);
}

void GLTFDocumentExtensionVRM::_parse_vrm_humanoid(Ref<GLTFState> p_state, const Dictionary &p_vrm_ext) {
	Ref<VRMHumanoid> humanoid;
	humanoid.instantiate();

	if (!p_vrm_ext.has("humanoid")) {
		p_state->set_additional_data("vrm_humanoid", humanoid);
		return;
	}

	const Dictionary &humanoid_dict = p_vrm_ext["humanoid"];
	if (!humanoid_dict.has("humanBones")) {
		p_state->set_additional_data("vrm_humanoid", humanoid);
		return;
	}

	const Dictionary &bones = humanoid_dict["humanBones"];
	TypedArray<GLTFNode> gltf_nodes = p_state->get_nodes();

	LocalVector<Variant> bone_keys = bones.get_key_list();
	for (const Variant &key : bone_keys) {
		String vrm_bone_name = key;
		const Dictionary &bone_info = bones[key];
		if (!bone_info.has("node")) {
			continue;
		}
		int node_idx = bone_info["node"];
		if (node_idx >= 0 && node_idx < gltf_nodes.size()) {
			Ref<GLTFNode> gltf_node = gltf_nodes[node_idx];
			humanoid->set_bone(vrm_bone_name, gltf_node->get_original_name());
		}
	}

	p_state->set_additional_data("vrm_humanoid", humanoid);
}

void GLTFDocumentExtensionVRM::_parse_vrm_expressions(Ref<GLTFState> p_state, const Dictionary &p_vrm_ext) {
	Dictionary expressions_dict;

	if (!p_vrm_ext.has("expressions")) {
		p_state->set_additional_data("vrm_expressions", expressions_dict);
		return;
	}

	const Dictionary &expr_root = p_vrm_ext["expressions"];

	auto parse_expression = [&](const String &p_name, const Dictionary &p_expr_dict) {
		Ref<VRMExpression> expr;
		expr.instantiate();
		expr->set_expression_name(p_name);

		if (p_expr_dict.has("isBinary")) {
			expr->set_is_binary(p_expr_dict["isBinary"]);
		}
		if (p_expr_dict.has("overrideBlink")) {
			String ob = p_expr_dict["overrideBlink"];
			if (ob == "block") {
				expr->set_override_blink(VRMExpression::OVERRIDE_BLOCK);
			} else if (ob == "blend") {
				expr->set_override_blink(VRMExpression::OVERRIDE_BLEND);
			}
		}
		if (p_expr_dict.has("overrideLookAt")) {
			String ol = p_expr_dict["overrideLookAt"];
			if (ol == "block") {
				expr->set_override_look_at(VRMExpression::OVERRIDE_BLOCK);
			} else if (ol == "blend") {
				expr->set_override_look_at(VRMExpression::OVERRIDE_BLEND);
			}
		}
		if (p_expr_dict.has("overrideMouth")) {
			String om = p_expr_dict["overrideMouth"];
			if (om == "block") {
				expr->set_override_mouth(VRMExpression::OVERRIDE_BLOCK);
			} else if (om == "blend") {
				expr->set_override_mouth(VRMExpression::OVERRIDE_BLEND);
			}
		}

		if (p_expr_dict.has("morphTargetBinds")) {
			Array binds = p_expr_dict["morphTargetBinds"];
			for (int i = 0; i < binds.size(); i++) {
				const Dictionary &bind = binds[i];
				int node_idx = bind.has("node") ? (int)bind["node"] : -1;
				int morph_idx = bind.has("index") ? (int)bind["index"] : 0;
				float weight = bind.has("weight") ? (float)bind["weight"] : 1.0f;
				if (node_idx >= 0) {
					// Store node index for now; resolve to NodePath in import_post.
					Dictionary d;
					d["gltf_node"] = node_idx;
					d["index"] = morph_idx;
					d["weight"] = weight;
					Array current = expr->get_morph_target_binds();
					current.push_back(d);
					expr->set_morph_target_binds(current);
				}
			}
		}

		if (p_expr_dict.has("materialColorBinds")) {
			Array binds = p_expr_dict["materialColorBinds"];
			for (int i = 0; i < binds.size(); i++) {
				const Dictionary &bind = binds[i];
				int mat_idx = bind.has("material") ? (int)bind["material"] : 0;
				String prop = bind.has("type") ? (String)bind["type"] : "";
				Color val;
				if (bind.has("targetValue")) {
					Array c = bind["targetValue"];
					if (c.size() >= 4) {
						val = Color((float)c[0], (float)c[1], (float)c[2], (float)c[3]);
					}
				}
				expr->add_material_color_bind(mat_idx, prop, val);
			}
		}

		if (p_expr_dict.has("textureTransformBinds")) {
			Array binds = p_expr_dict["textureTransformBinds"];
			for (int i = 0; i < binds.size(); i++) {
				const Dictionary &bind = binds[i];
				int mat_idx = bind.has("material") ? (int)bind["material"] : 0;
				Vector2 offset;
				Vector2 scale = Vector2(1, 1);
				if (bind.has("offset")) {
					Array o = bind["offset"];
					if (o.size() >= 2) {
						offset = Vector2((float)o[0], (float)o[1]);
					}
				}
				if (bind.has("scale")) {
					Array s = bind["scale"];
					if (s.size() >= 2) {
						scale = Vector2((float)s[0], (float)s[1]);
					}
				}
				expr->add_texture_transform_bind(mat_idx, offset, scale);
			}
		}

		expressions_dict[p_name] = expr;
	};

	// Preset expressions.
	if (expr_root.has("preset")) {
		const Dictionary &preset = expr_root["preset"];
		LocalVector<Variant> keys = preset.get_key_list();
		for (const Variant &key : keys) {
			parse_expression(key, preset[key]);
		}
	}

	// Custom expressions.
	if (expr_root.has("custom")) {
		const Dictionary &custom = expr_root["custom"];
		LocalVector<Variant> custom_keys = custom.get_key_list();
		for (const Variant &key : custom_keys) {
			parse_expression(key, custom[key]);
		}
	}

	p_state->set_additional_data("vrm_expressions", expressions_dict);
}

Error GLTFDocumentExtensionVRM::import_post_parse(Ref<GLTFState> p_state) {
	Dictionary json = p_state->get_json();
	if (!json.has("extensions")) {
		return OK;
	}
	const Dictionary &extensions = json["extensions"];
	if (!extensions.has(VRM_EXT_VRM)) {
		return OK;
	}
	const Dictionary &vrm_ext = extensions[VRM_EXT_VRM];

	_parse_vrm_meta(p_state, vrm_ext);
	_parse_vrm_humanoid(p_state, vrm_ext);
	_parse_vrm_expressions(p_state, vrm_ext);

	// Store the raw spring bone / node constraint / mtoon JSON for import_post.
	if (extensions.has(VRM_EXT_SPRING_BONE)) {
		p_state->set_additional_data("vrm_spring_bone_json", extensions[VRM_EXT_SPRING_BONE]);
	}
	if (extensions.has(VRM_EXT_MATERIALS_MTOON)) {
		p_state->set_additional_data("vrm_mtoon_json", extensions[VRM_EXT_MATERIALS_MTOON]);
	}

	// Node constraints are per-node extensions, parse them in import_post.
	return OK;
}

// ---- Scene tree helpers ----

Node *GLTFDocumentExtensionVRM::_find_skeleton_node(Node *p_root) const {
	if (!p_root) {
		return nullptr;
	}
	if (Object::cast_to<Skeleton3D>(p_root)) {
		return p_root;
	}
	for (int i = 0; i < p_root->get_child_count(); i++) {
		Node *found = _find_skeleton_node(p_root->get_child(i));
		if (found) {
			return found;
		}
	}
	return nullptr;
}

Skeleton3D *GLTFDocumentExtensionVRM::_find_skeleton3d(Node *p_root) const {
	return Object::cast_to<Skeleton3D>(_find_skeleton_node(p_root));
}

// ---- Spring bones (import_post) ----

void GLTFDocumentExtensionVRM::_setup_spring_bones(Ref<GLTFState> p_state, Node *p_root) {
	Variant sb_json_var = p_state->get_additional_data("vrm_spring_bone_json");
	if (sb_json_var.get_type() != Variant::DICTIONARY) {
		return;
	}
	const Dictionary &sb_json = sb_json_var;

	Skeleton3D *skeleton = _find_skeleton3d(p_root);
	if (!skeleton) {
		return;
	}

	// First, create colliders.
	HashMap<int, SpringBoneCollision3D *> collider_map;
	if (sb_json.has("colliders")) {
		Array colliders = sb_json["colliders"];
		for (int i = 0; i < colliders.size(); i++) {
			const Dictionary &col = colliders[i];
			int node_idx = col.has("node") ? (int)col["node"] : -1;
			if (node_idx < 0) {
				continue;
			}

			Ref<GLTFNode> gltf_node;
			TypedArray<GLTFNode> nodes = p_state->get_nodes();
			if (node_idx >= 0 && node_idx < nodes.size()) {
				gltf_node = nodes[node_idx];
			}

			if (col.has("shape")) {
				const Dictionary &shape = col["shape"];

				SpringBoneCollision3D *collision = memnew(SpringBoneCollision3D);
				collision->set_name("VRMCollider_" + itos(i));

				if (gltf_node.is_valid()) {
					collision->set_bone_name(gltf_node->get_original_name());
				}

				if (shape.has("sphere")) {
					const Dictionary &sphere = shape["sphere"];
					Vector3 offset;
					if (sphere.has("offset")) {
						Array o = sphere["offset"];
						if (o.size() >= 3) {
							offset = Vector3((float)o[0], (float)o[1], -(float)o[2]);
						}
					}
					collision->set_position_offset(offset);
				} else if (shape.has("capsule")) {
					const Dictionary &capsule = shape["capsule"];
					Vector3 offset;
					if (capsule.has("offset")) {
						Array o = capsule["offset"];
						if (o.size() >= 3) {
							offset = Vector3((float)o[0], (float)o[1], -(float)o[2]);
						}
					}
					collision->set_position_offset(offset);
				}

				skeleton->add_child(collision, true);
				collision->set_owner(p_root);
				collider_map[i] = collision;
			}
		}
	}

	// Collider groups.
	HashMap<int, Vector<int>> collider_group_map;
	if (sb_json.has("colliderGroups")) {
		Array groups = sb_json["colliderGroups"];
		for (int i = 0; i < groups.size(); i++) {
			const Dictionary &group = groups[i];
			Vector<int> collider_indices;
			if (group.has("colliders")) {
				Array cols = group["colliders"];
				for (int j = 0; j < cols.size(); j++) {
					collider_indices.push_back((int)cols[j]);
				}
			}
			collider_group_map[i] = collider_indices;
		}
	}

	// Spring chains.
	if (sb_json.has("springs")) {
		Array springs = sb_json["springs"];
		SpringBoneSimulator3D *simulator = memnew(SpringBoneSimulator3D);
		simulator->set_name("VRMSpringBoneSimulator");
		skeleton->add_child(simulator, true);
		simulator->set_owner(p_root);
		simulator->set_setting_count(springs.size());

		for (int s = 0; s < springs.size(); s++) {
			const Dictionary &spring = springs[s];

			if (!spring.has("joints") || ((Array)spring["joints"]).size() == 0) {
				continue;
			}

			Array joints = spring["joints"];
			TypedArray<GLTFNode> nodes = p_state->get_nodes();

			// Find root and end bones from the joints array.
			const Dictionary &first_joint = joints[0];
			const Dictionary &last_joint = joints[joints.size() - 1];

			int root_node_idx = first_joint.has("node") ? (int)first_joint["node"] : -1;
			int end_node_idx = last_joint.has("node") ? (int)last_joint["node"] : -1;

			if (root_node_idx >= 0 && root_node_idx < nodes.size()) {
				Ref<GLTFNode> root_gltf = nodes[root_node_idx];
				simulator->set_root_bone_name(s, root_gltf->get_original_name());
			}
			if (end_node_idx >= 0 && end_node_idx < nodes.size()) {
				Ref<GLTFNode> end_gltf = nodes[end_node_idx];
				simulator->set_end_bone_name(s, end_gltf->get_original_name());
			}

			// Apply physics from the first joint as the global setting for this chain.
			float stiffness = first_joint.has("stiffness") ? (float)first_joint["stiffness"] : 1.0f;
			float drag = first_joint.has("dragForce") ? (float)first_joint["dragForce"] : 0.4f;
			float gravity_power = first_joint.has("gravityPower") ? (float)first_joint["gravityPower"] : 0.0f;
			float hit_radius = first_joint.has("hitRadius") ? (float)first_joint["hitRadius"] : 0.02f;

			simulator->set_stiffness(s, stiffness);
			simulator->set_drag(s, drag);
			simulator->set_gravity(s, gravity_power);
			simulator->set_radius(s, hit_radius);

			if (first_joint.has("gravityDir")) {
				Array gd = first_joint["gravityDir"];
				if (gd.size() >= 3) {
					simulator->set_gravity_direction(s, Vector3((float)gd[0], (float)gd[1], -(float)gd[2]));
				}
			}

			// Extend end bone so the chain reaches beyond the last joint.
			simulator->set_extend_end_bone(s, true);
			simulator->set_end_bone_direction(s, SpringBoneSimulator3D::BONE_DIRECTION_FROM_PARENT);

			// Add collisions from collider groups.
			if (spring.has("colliderGroups")) {
				Array spring_groups = spring["colliderGroups"];
				int collision_idx = 0;
				for (int g = 0; g < spring_groups.size(); g++) {
					int group_idx = spring_groups[g];
					if (collider_group_map.has(group_idx)) {
						const Vector<int> &group_colliders = collider_group_map[group_idx];
						for (int c = 0; c < group_colliders.size(); c++) {
							int col_idx = group_colliders[c];
							if (collider_map.has(col_idx)) {
								SpringBoneCollision3D *col_node = collider_map[col_idx];
								simulator->set_enable_all_child_collisions(s, false);
								simulator->set_collision_count(s, collision_idx + 1);
								simulator->set_collision_path(s, collision_idx, simulator->get_path_to(col_node));
								collision_idx++;
							}
						}
					}
				}
			}
		}
	}
}

// ---- Node constraints (import_post) ----

void GLTFDocumentExtensionVRM::_setup_node_constraints(Ref<GLTFState> p_state, Node *p_root) {
	Skeleton3D *skeleton = _find_skeleton3d(p_root);
	if (!skeleton) {
		return;
	}

	Dictionary json = p_state->get_json();
	if (!json.has("nodes")) {
		return;
	}

	Array json_nodes = json["nodes"];
	TypedArray<GLTFNode> gltf_nodes = p_state->get_nodes();

	for (int i = 0; i < json_nodes.size(); i++) {
		const Dictionary &node_json = json_nodes[i];
		if (!node_json.has("extensions")) {
			continue;
		}
		const Dictionary &node_ext = node_json["extensions"];
		if (!node_ext.has(VRM_EXT_NODE_CONSTRAINT)) {
			continue;
		}
		const Dictionary &constraint_ext = node_ext[VRM_EXT_NODE_CONSTRAINT];
		if (!constraint_ext.has("constraint")) {
			continue;
		}
		const Dictionary &constraint = constraint_ext["constraint"];

		if (i >= gltf_nodes.size()) {
			continue;
		}
		Ref<GLTFNode> target_gltf = gltf_nodes[i];
		String target_bone = target_gltf->get_original_name();

		if (constraint.has("roll")) {
			const Dictionary &roll = constraint["roll"];
			int source_idx = roll.has("source") ? (int)roll["source"] : -1;
			float weight = roll.has("weight") ? (float)roll["weight"] : 1.0f;

			if (source_idx >= 0 && source_idx < gltf_nodes.size()) {
				Ref<GLTFNode> source_gltf = gltf_nodes[source_idx];

				BoneConstraint3D *bc = memnew(BoneConstraint3D);
				bc->set_name("VRMRollConstraint_" + target_bone);
				skeleton->add_child(bc, true);
				bc->set_owner(p_root);
				bc->set_setting_count(1);
				bc->set_apply_bone_name(0, target_bone);
				bc->set_reference_bone_name(0, source_gltf->get_original_name());
				bc->set_amount(0, weight);
			}
		}

		if (constraint.has("aim")) {
			const Dictionary &aim = constraint["aim"];
			int source_idx = aim.has("source") ? (int)aim["source"] : -1;
			float weight = aim.has("weight") ? (float)aim["weight"] : 1.0f;

			if (source_idx >= 0 && source_idx < gltf_nodes.size()) {
				Ref<GLTFNode> source_gltf = gltf_nodes[source_idx];

				LookAtModifier3D *look_at = memnew(LookAtModifier3D);
				look_at->set_name("VRMAimConstraint_" + target_bone);
				skeleton->add_child(look_at, true);
				look_at->set_owner(p_root);
				look_at->set_influence(weight);
			}
		}

		if (constraint.has("rotation")) {
			const Dictionary &rotation = constraint["rotation"];
			int source_idx = rotation.has("source") ? (int)rotation["source"] : -1;
			float weight = rotation.has("weight") ? (float)rotation["weight"] : 1.0f;

			if (source_idx >= 0 && source_idx < gltf_nodes.size()) {
				Ref<GLTFNode> source_gltf = gltf_nodes[source_idx];

				BoneConstraint3D *bc = memnew(BoneConstraint3D);
				bc->set_name("VRMRotationConstraint_" + target_bone);
				skeleton->add_child(bc, true);
				bc->set_owner(p_root);
				bc->set_setting_count(1);
				bc->set_apply_bone_name(0, target_bone);
				bc->set_reference_bone_name(0, source_gltf->get_original_name());
				bc->set_amount(0, weight);
			}
		}
	}
}

// ---- MToon materials (import_post) ----

void GLTFDocumentExtensionVRM::_setup_mtoon_materials(Ref<GLTFState> p_state, Node *p_root) {
	Dictionary json = p_state->get_json();
	if (!json.has("materials")) {
		return;
	}

	Array json_materials = json["materials"];
	TypedArray<Material> materials = p_state->get_materials();
	TypedArray<Texture2D> images = p_state->get_images();

	for (int i = 0; i < json_materials.size(); i++) {
		const Dictionary &mat_json = json_materials[i];
		if (!mat_json.has("extensions")) {
			continue;
		}
		const Dictionary &mat_ext = mat_json["extensions"];
		if (!mat_ext.has(VRM_EXT_MATERIALS_MTOON)) {
			continue;
		}
		const Dictionary &mtoon = mat_ext[VRM_EXT_MATERIALS_MTOON];

		Ref<VRMMToonMaterial> mtoon_mat;
		mtoon_mat.instantiate();

		// Read PBR base color as lit color.
		if (mat_json.has("pbrMetallicRoughness")) {
			const Dictionary &pbr = mat_json["pbrMetallicRoughness"];
			if (pbr.has("baseColorFactor")) {
				Array c = pbr["baseColorFactor"];
				if (c.size() >= 4) {
					mtoon_mat->set_lit_color(Color((float)c[0], (float)c[1], (float)c[2], (float)c[3]));
				}
			}
			if (pbr.has("baseColorTexture")) {
				const Dictionary &tex_info = pbr["baseColorTexture"];
				if (tex_info.has("index")) {
					int tex_idx = tex_info["index"];
					TypedArray<GLTFTexture> textures = p_state->get_textures();
					if (tex_idx >= 0 && tex_idx < textures.size()) {
						Ref<GLTFTexture> gltf_tex = textures[tex_idx];
						int img_idx = gltf_tex->get_src_image();
						if (img_idx >= 0 && img_idx < images.size()) {
							mtoon_mat->set_lit_texture(images[img_idx]);
						}
					}
				}
			}
		}

		// Alpha.
		if (mat_json.has("alphaMode")) {
			String alpha_mode = mat_json["alphaMode"];
			if (alpha_mode == "MASK") {
				mtoon_mat->set_transparent_mode(VRMMToonMaterial::TRANSPARENT_MODE_CUTOUT);
				if (mat_json.has("alphaCutoff")) {
					mtoon_mat->set_alpha_cutoff((float)mat_json["alphaCutoff"]);
				}
			} else if (alpha_mode == "BLEND") {
				mtoon_mat->set_transparent_mode(VRMMToonMaterial::TRANSPARENT_MODE_TRANSPARENT);
			}
		}

		// Emissive.
		if (mat_json.has("emissiveFactor")) {
			Array e = mat_json["emissiveFactor"];
			if (e.size() >= 3) {
				mtoon_mat->set_emission_color(Color((float)e[0], (float)e[1], (float)e[2], 1.0f));
			}
		}

		// Normal.
		if (mat_json.has("normalTexture")) {
			const Dictionary &norm = mat_json["normalTexture"];
			if (norm.has("scale")) {
				mtoon_mat->set_normal_scale((float)norm["scale"]);
			}
		}

		// MToon specific properties.
		if (mtoon.has("shadeColorFactor")) {
			Array c = mtoon["shadeColorFactor"];
			if (c.size() >= 3) {
				mtoon_mat->set_shade_color(Color((float)c[0], (float)c[1], (float)c[2], 1.0f));
			}
		}
		if (mtoon.has("shadingShiftFactor")) {
			mtoon_mat->set_shading_shift((float)mtoon["shadingShiftFactor"]);
		}
		if (mtoon.has("shadingToonyFactor")) {
			mtoon_mat->set_shading_toony((float)mtoon["shadingToonyFactor"]);
		}
		if (mtoon.has("giEqualizationFactor")) {
			mtoon_mat->set_gi_equalization((float)mtoon["giEqualizationFactor"]);
		}
		if (mtoon.has("parametricRimColorFactor")) {
			Array c = mtoon["parametricRimColorFactor"];
			if (c.size() >= 3) {
				mtoon_mat->set_rim_color(Color((float)c[0], (float)c[1], (float)c[2], 1.0f));
			}
		}
		if (mtoon.has("parametricRimFresnelPowerFactor")) {
			mtoon_mat->set_rim_fresnel_power((float)mtoon["parametricRimFresnelPowerFactor"]);
		}
		if (mtoon.has("parametricRimLiftFactor")) {
			mtoon_mat->set_rim_lift((float)mtoon["parametricRimLiftFactor"]);
		}
		if (mtoon.has("rimLightingMixFactor")) {
			mtoon_mat->set_rim_lighting_mix((float)mtoon["rimLightingMixFactor"]);
		}
		if (mtoon.has("outlineWidthMode")) {
			String mode = mtoon["outlineWidthMode"];
			if (mode == "worldCoordinates") {
				mtoon_mat->set_outline_width_mode(VRMMToonMaterial::OUTLINE_WIDTH_WORLD_COORDINATES);
			} else if (mode == "screenCoordinates") {
				mtoon_mat->set_outline_width_mode(VRMMToonMaterial::OUTLINE_WIDTH_SCREEN_COORDINATES);
			}
		}
		if (mtoon.has("outlineWidthFactor")) {
			mtoon_mat->set_outline_width((float)mtoon["outlineWidthFactor"]);
		}
		if (mtoon.has("outlineColorFactor")) {
			Array c = mtoon["outlineColorFactor"];
			if (c.size() >= 3) {
				mtoon_mat->set_outline_color(Color((float)c[0], (float)c[1], (float)c[2], 1.0f));
			}
		}
		if (mtoon.has("outlineLightingMixFactor")) {
			mtoon_mat->set_outline_lighting_mix((float)mtoon["outlineLightingMixFactor"]);
		}

		// Replace original material.
		if (i < materials.size()) {
			materials[i] = mtoon_mat;
		}
	}

	p_state->set_materials(materials);

	// Apply to existing MeshInstance3D nodes.
	_apply_materials_recursive(p_root, p_state);
}

void GLTFDocumentExtensionVRM::_apply_materials_recursive(Node *p_node, Ref<GLTFState> p_state) {
	MeshInstance3D *mesh_inst = Object::cast_to<MeshInstance3D>(p_node);
	if (mesh_inst) {
		Ref<Mesh> mesh = mesh_inst->get_mesh();
		if (mesh.is_valid()) {
			TypedArray<Material> materials = p_state->get_materials();
			for (int i = 0; i < mesh->get_surface_count(); i++) {
				Ref<Material> orig = mesh->surface_get_material(i);
				for (int m = 0; m < materials.size(); m++) {
					Ref<VRMMToonMaterial> mtoon = materials[m];
					if (mtoon.is_valid()) {
						// Apply MToon override on surface where the original was replaced.
						if (mesh_inst->get_surface_override_material_count() > i) {
							Ref<Material> override_mat = mesh_inst->get_surface_override_material(i);
							if (override_mat == orig) {
								mesh_inst->set_surface_override_material(i, mtoon);
								break;
							}
						}
					}
				}
			}
		}
	}
	for (int i = 0; i < p_node->get_child_count(); i++) {
		_apply_materials_recursive(p_node->get_child(i), p_state);
	}
}

// ---- Expressions (import_post) ----

void GLTFDocumentExtensionVRM::_setup_expressions(Ref<GLTFState> p_state, Node *p_root, VRMTopLevel *p_vrm_top) {
	Variant expr_var = p_state->get_additional_data("vrm_expressions");
	if (expr_var.get_type() != Variant::DICTIONARY) {
		return;
	}
	Dictionary expressions = expr_var;

	LocalVector<Variant> expr_keys = expressions.get_key_list();
	for (const Variant &key : expr_keys) {
		StringName expr_name = key;
		Ref<VRMExpression> expr = expressions[key];
		if (expr.is_null()) {
			continue;
		}

		// Resolve GLTF node indices to NodePaths relative to VRMTopLevel.
		Array morph_binds = expr->get_morph_target_binds();
		Array resolved_binds;
		for (int i = 0; i < morph_binds.size(); i++) {
			Dictionary bind = morph_binds[i];
			if (bind.has("gltf_node")) {
				int gltf_idx = bind["gltf_node"];
				Node *scene_node = p_state->get_scene_node(gltf_idx);
				if (scene_node) {
					Dictionary resolved;
					resolved["node"] = p_vrm_top->get_path_to(scene_node);
					resolved["index"] = bind["index"];
					resolved["weight"] = bind["weight"];
					resolved_binds.push_back(resolved);
				}
			} else {
				resolved_binds.push_back(bind);
			}
		}
		expr->set_morph_target_binds(resolved_binds);

		p_vrm_top->add_expression(expr_name, expr);
	}
}

// ---- import_post ----

Error GLTFDocumentExtensionVRM::import_post(Ref<GLTFState> p_state, Node *p_node) {
	if (!p_node) {
		return OK;
	}

	// Add a VRMTopLevel child to the scene root to hold all VRM data.
	VRMTopLevel *vrm_top = memnew(VRMTopLevel);
	vrm_top->set_name("VRMTopLevel");
	p_node->add_child(vrm_top, true);
	vrm_top->set_owner(p_node);

	// Set meta + humanoid from parsed data.
	Variant meta_var = p_state->get_additional_data("vrm_meta");
	if (meta_var.get_type() == Variant::OBJECT) {
		vrm_top->set_vrm_meta(meta_var);
	}

	Variant humanoid_var = p_state->get_additional_data("vrm_humanoid");
	if (humanoid_var.get_type() == Variant::OBJECT) {
		vrm_top->set_vrm_humanoid(humanoid_var);
	}

	// Setup features using the scene tree.
	_setup_mtoon_materials(p_state, p_node);
	_setup_spring_bones(p_state, p_node);
	_setup_node_constraints(p_state, p_node);
	_setup_expressions(p_state, p_node, vrm_top);

	// Store a reference on the root for easy lookup.
	p_node->set_meta("vrm_top_level", vrm_top);

	return OK;
}

void GLTFDocumentExtensionVRM::_set_owner_recursive(Node *p_node, Node *p_owner) {
	for (int i = 0; i < p_node->get_child_count(); i++) {
		Node *child = p_node->get_child(i);
		child->set_owner(p_owner);
		_set_owner_recursive(child, p_owner);
	}
}
