/**************************************************************************/
/*  vrm_meta.cpp                                                          */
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

#include "vrm_meta.h"

void VRMMeta::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_vrm_name", "name"), &VRMMeta::set_vrm_name);
	ClassDB::bind_method(D_METHOD("get_vrm_name"), &VRMMeta::get_vrm_name);

	ClassDB::bind_method(D_METHOD("set_version", "version"), &VRMMeta::set_version);
	ClassDB::bind_method(D_METHOD("get_version"), &VRMMeta::get_version);

	ClassDB::bind_method(D_METHOD("set_spec_version", "version"), &VRMMeta::set_spec_version);
	ClassDB::bind_method(D_METHOD("get_spec_version"), &VRMMeta::get_spec_version);

	ClassDB::bind_method(D_METHOD("set_authors", "authors"), &VRMMeta::set_authors);
	ClassDB::bind_method(D_METHOD("get_authors"), &VRMMeta::get_authors);

	ClassDB::bind_method(D_METHOD("set_copyright_information", "info"), &VRMMeta::set_copyright_information);
	ClassDB::bind_method(D_METHOD("get_copyright_information"), &VRMMeta::get_copyright_information);

	ClassDB::bind_method(D_METHOD("set_contact_information", "info"), &VRMMeta::set_contact_information);
	ClassDB::bind_method(D_METHOD("get_contact_information"), &VRMMeta::get_contact_information);

	ClassDB::bind_method(D_METHOD("set_references", "refs"), &VRMMeta::set_references);
	ClassDB::bind_method(D_METHOD("get_references"), &VRMMeta::get_references);

	ClassDB::bind_method(D_METHOD("set_third_party_licenses", "licenses"), &VRMMeta::set_third_party_licenses);
	ClassDB::bind_method(D_METHOD("get_third_party_licenses"), &VRMMeta::get_third_party_licenses);

	ClassDB::bind_method(D_METHOD("set_thumbnail_image", "image"), &VRMMeta::set_thumbnail_image);
	ClassDB::bind_method(D_METHOD("get_thumbnail_image"), &VRMMeta::get_thumbnail_image);

	ClassDB::bind_method(D_METHOD("set_avatar_permission", "permission"), &VRMMeta::set_avatar_permission);
	ClassDB::bind_method(D_METHOD("get_avatar_permission"), &VRMMeta::get_avatar_permission);

	ClassDB::bind_method(D_METHOD("set_allow_excessively_violent_usage", "allow"), &VRMMeta::set_allow_excessively_violent_usage);
	ClassDB::bind_method(D_METHOD("get_allow_excessively_violent_usage"), &VRMMeta::get_allow_excessively_violent_usage);

	ClassDB::bind_method(D_METHOD("set_allow_excessively_sexual_usage", "allow"), &VRMMeta::set_allow_excessively_sexual_usage);
	ClassDB::bind_method(D_METHOD("get_allow_excessively_sexual_usage"), &VRMMeta::get_allow_excessively_sexual_usage);

	ClassDB::bind_method(D_METHOD("set_commercial_usage", "usage"), &VRMMeta::set_commercial_usage);
	ClassDB::bind_method(D_METHOD("get_commercial_usage"), &VRMMeta::get_commercial_usage);

	ClassDB::bind_method(D_METHOD("set_allow_political_or_religious_usage", "allow"), &VRMMeta::set_allow_political_or_religious_usage);
	ClassDB::bind_method(D_METHOD("get_allow_political_or_religious_usage"), &VRMMeta::get_allow_political_or_religious_usage);

	ClassDB::bind_method(D_METHOD("set_allow_antisocial_or_hate_usage", "allow"), &VRMMeta::set_allow_antisocial_or_hate_usage);
	ClassDB::bind_method(D_METHOD("get_allow_antisocial_or_hate_usage"), &VRMMeta::get_allow_antisocial_or_hate_usage);

	ClassDB::bind_method(D_METHOD("set_credit_notation", "notation"), &VRMMeta::set_credit_notation);
	ClassDB::bind_method(D_METHOD("get_credit_notation"), &VRMMeta::get_credit_notation);

	ClassDB::bind_method(D_METHOD("set_modification", "modification"), &VRMMeta::set_modification);
	ClassDB::bind_method(D_METHOD("get_modification"), &VRMMeta::get_modification);

	ClassDB::bind_method(D_METHOD("set_other_license_url", "url"), &VRMMeta::set_other_license_url);
	ClassDB::bind_method(D_METHOD("get_other_license_url"), &VRMMeta::get_other_license_url);

	ADD_PROPERTY(PropertyInfo(Variant::STRING, "vrm_name"), "set_vrm_name", "get_vrm_name");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "version"), "set_version", "get_version");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "spec_version"), "set_spec_version", "get_spec_version");
	ADD_PROPERTY(PropertyInfo(Variant::PACKED_STRING_ARRAY, "authors"), "set_authors", "get_authors");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "copyright_information"), "set_copyright_information", "get_copyright_information");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "contact_information"), "set_contact_information", "get_contact_information");
	ADD_PROPERTY(PropertyInfo(Variant::PACKED_STRING_ARRAY, "references"), "set_references", "get_references");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "third_party_licenses", PROPERTY_HINT_MULTILINE_TEXT), "set_third_party_licenses", "get_third_party_licenses");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "thumbnail_image", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_thumbnail_image", "get_thumbnail_image");

	ADD_GROUP("Permissions", "");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "avatar_permission", PROPERTY_HINT_ENUM, "Only Author,Only Separately Licensed Person,Everyone"), "set_avatar_permission", "get_avatar_permission");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "allow_excessively_violent_usage"), "set_allow_excessively_violent_usage", "get_allow_excessively_violent_usage");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "allow_excessively_sexual_usage"), "set_allow_excessively_sexual_usage", "get_allow_excessively_sexual_usage");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "commercial_usage", PROPERTY_HINT_ENUM, "Personal Non-Profit,Personal Profit,Corporation"), "set_commercial_usage", "get_commercial_usage");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "allow_political_or_religious_usage"), "set_allow_political_or_religious_usage", "get_allow_political_or_religious_usage");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "allow_antisocial_or_hate_usage"), "set_allow_antisocial_or_hate_usage", "get_allow_antisocial_or_hate_usage");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "credit_notation", PROPERTY_HINT_ENUM, "Required,Unnecessary"), "set_credit_notation", "get_credit_notation");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "modification", PROPERTY_HINT_ENUM, "Prohibited,Allow Modification,Allow Modification Redistribution"), "set_modification", "get_modification");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "other_license_url"), "set_other_license_url", "get_other_license_url");

	BIND_ENUM_CONSTANT(AVATAR_PERMISSION_ONLY_AUTHOR);
	BIND_ENUM_CONSTANT(AVATAR_PERMISSION_ONLY_SEPARATELY_LICENSED_PERSON);
	BIND_ENUM_CONSTANT(AVATAR_PERMISSION_EVERYONE);

	BIND_ENUM_CONSTANT(COMMERCIAL_USAGE_PERSONAL_NON_PROFIT);
	BIND_ENUM_CONSTANT(COMMERCIAL_USAGE_PERSONAL_PROFIT);
	BIND_ENUM_CONSTANT(COMMERCIAL_USAGE_CORPORATION);

	BIND_ENUM_CONSTANT(CREDIT_NOTATION_REQUIRED);
	BIND_ENUM_CONSTANT(CREDIT_NOTATION_UNNECESSARY);

	BIND_ENUM_CONSTANT(MODIFICATION_PROHIBITED);
	BIND_ENUM_CONSTANT(MODIFICATION_ALLOW_MODIFICATION);
	BIND_ENUM_CONSTANT(MODIFICATION_ALLOW_MODIFICATION_REDISTRIBUTION);
}

void VRMMeta::set_vrm_name(const String &p_name) {
	vrm_name = p_name;
}
String VRMMeta::get_vrm_name() const {
	return vrm_name;
}

void VRMMeta::set_version(const String &p_version) {
	version = p_version;
}
String VRMMeta::get_version() const {
	return version;
}

void VRMMeta::set_spec_version(const String &p_version) {
	spec_version = p_version;
}
String VRMMeta::get_spec_version() const {
	return spec_version;
}

void VRMMeta::set_authors(const Vector<String> &p_authors) {
	authors = p_authors;
}
Vector<String> VRMMeta::get_authors() const {
	return authors;
}

void VRMMeta::set_copyright_information(const String &p_info) {
	copyright_information = p_info;
}
String VRMMeta::get_copyright_information() const {
	return copyright_information;
}

void VRMMeta::set_contact_information(const String &p_info) {
	contact_information = p_info;
}
String VRMMeta::get_contact_information() const {
	return contact_information;
}

void VRMMeta::set_references(const Vector<String> &p_refs) {
	references = p_refs;
}
Vector<String> VRMMeta::get_references() const {
	return references;
}

void VRMMeta::set_third_party_licenses(const String &p_licenses) {
	third_party_licenses = p_licenses;
}
String VRMMeta::get_third_party_licenses() const {
	return third_party_licenses;
}

void VRMMeta::set_thumbnail_image(const Ref<Texture2D> &p_image) {
	thumbnail_image = p_image;
}
Ref<Texture2D> VRMMeta::get_thumbnail_image() const {
	return thumbnail_image;
}

void VRMMeta::set_avatar_permission(AvatarPermission p_perm) {
	avatar_permission = p_perm;
}
VRMMeta::AvatarPermission VRMMeta::get_avatar_permission() const {
	return avatar_permission;
}

void VRMMeta::set_allow_excessively_violent_usage(bool p_allow) {
	allow_excessively_violent_usage = p_allow;
}
bool VRMMeta::get_allow_excessively_violent_usage() const {
	return allow_excessively_violent_usage;
}

void VRMMeta::set_allow_excessively_sexual_usage(bool p_allow) {
	allow_excessively_sexual_usage = p_allow;
}
bool VRMMeta::get_allow_excessively_sexual_usage() const {
	return allow_excessively_sexual_usage;
}

void VRMMeta::set_commercial_usage(CommercialUsage p_usage) {
	commercial_usage = p_usage;
}
VRMMeta::CommercialUsage VRMMeta::get_commercial_usage() const {
	return commercial_usage;
}

void VRMMeta::set_allow_political_or_religious_usage(bool p_allow) {
	allow_political_or_religious_usage = p_allow;
}
bool VRMMeta::get_allow_political_or_religious_usage() const {
	return allow_political_or_religious_usage;
}

void VRMMeta::set_allow_antisocial_or_hate_usage(bool p_allow) {
	allow_antisocial_or_hate_usage = p_allow;
}
bool VRMMeta::get_allow_antisocial_or_hate_usage() const {
	return allow_antisocial_or_hate_usage;
}

void VRMMeta::set_credit_notation(CreditNotation p_notation) {
	credit_notation = p_notation;
}
VRMMeta::CreditNotation VRMMeta::get_credit_notation() const {
	return credit_notation;
}

void VRMMeta::set_modification(Modification p_mod) {
	modification = p_mod;
}
VRMMeta::Modification VRMMeta::get_modification() const {
	return modification;
}

void VRMMeta::set_other_license_url(const String &p_url) {
	other_license_url = p_url;
}
String VRMMeta::get_other_license_url() const {
	return other_license_url;
}
