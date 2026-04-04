/**************************************************************************/
/*  vrm_meta.h                                                            */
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
#include "scene/resources/texture.h"

class VRMMeta : public Resource {
	GDCLASS(VRMMeta, Resource);

public:
	enum AvatarPermission {
		AVATAR_PERMISSION_ONLY_AUTHOR,
		AVATAR_PERMISSION_ONLY_SEPARATELY_LICENSED_PERSON,
		AVATAR_PERMISSION_EVERYONE,
	};

	enum CommercialUsage {
		COMMERCIAL_USAGE_PERSONAL_NON_PROFIT,
		COMMERCIAL_USAGE_PERSONAL_PROFIT,
		COMMERCIAL_USAGE_CORPORATION,
	};

	enum CreditNotation {
		CREDIT_NOTATION_REQUIRED,
		CREDIT_NOTATION_UNNECESSARY,
	};

	enum Modification {
		MODIFICATION_PROHIBITED,
		MODIFICATION_ALLOW_MODIFICATION,
		MODIFICATION_ALLOW_MODIFICATION_REDISTRIBUTION,
	};

private:
	String vrm_name;
	String version;
	String spec_version;
	Vector<String> authors;
	String copyright_information;
	String contact_information;
	Vector<String> references;
	String third_party_licenses;
	Ref<Texture2D> thumbnail_image;

	AvatarPermission avatar_permission = AVATAR_PERMISSION_ONLY_AUTHOR;
	bool allow_excessively_violent_usage = false;
	bool allow_excessively_sexual_usage = false;
	CommercialUsage commercial_usage = COMMERCIAL_USAGE_PERSONAL_NON_PROFIT;
	bool allow_political_or_religious_usage = false;
	bool allow_antisocial_or_hate_usage = false;
	CreditNotation credit_notation = CREDIT_NOTATION_REQUIRED;
	Modification modification = MODIFICATION_PROHIBITED;
	String other_license_url;

protected:
	static void _bind_methods();

public:
	void set_vrm_name(const String &p_name);
	String get_vrm_name() const;

	void set_version(const String &p_version);
	String get_version() const;

	void set_spec_version(const String &p_version);
	String get_spec_version() const;

	void set_authors(const Vector<String> &p_authors);
	Vector<String> get_authors() const;

	void set_copyright_information(const String &p_info);
	String get_copyright_information() const;

	void set_contact_information(const String &p_info);
	String get_contact_information() const;

	void set_references(const Vector<String> &p_refs);
	Vector<String> get_references() const;

	void set_third_party_licenses(const String &p_licenses);
	String get_third_party_licenses() const;

	void set_thumbnail_image(const Ref<Texture2D> &p_image);
	Ref<Texture2D> get_thumbnail_image() const;

	void set_avatar_permission(AvatarPermission p_perm);
	AvatarPermission get_avatar_permission() const;

	void set_allow_excessively_violent_usage(bool p_allow);
	bool get_allow_excessively_violent_usage() const;

	void set_allow_excessively_sexual_usage(bool p_allow);
	bool get_allow_excessively_sexual_usage() const;

	void set_commercial_usage(CommercialUsage p_usage);
	CommercialUsage get_commercial_usage() const;

	void set_allow_political_or_religious_usage(bool p_allow);
	bool get_allow_political_or_religious_usage() const;

	void set_allow_antisocial_or_hate_usage(bool p_allow);
	bool get_allow_antisocial_or_hate_usage() const;

	void set_credit_notation(CreditNotation p_notation);
	CreditNotation get_credit_notation() const;

	void set_modification(Modification p_mod);
	Modification get_modification() const;

	void set_other_license_url(const String &p_url);
	String get_other_license_url() const;
};

VARIANT_ENUM_CAST(VRMMeta::AvatarPermission);
VARIANT_ENUM_CAST(VRMMeta::CommercialUsage);
VARIANT_ENUM_CAST(VRMMeta::CreditNotation);
VARIANT_ENUM_CAST(VRMMeta::Modification);
