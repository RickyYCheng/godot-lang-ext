// Copyright (c) 2025-present RickyYC
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//		http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//

#ifndef MY_SCRIPT_H
#define MY_SCRIPT_H

#include <godot_cpp/classes/script_extension.hpp>

#include "my_script_language.h"

using namespace godot;

class MyScriptLanguage;

class MyScript : public ScriptExtension {
    GDCLASS(MyScript, ScriptExtension);

private:
    MyScriptLanguage* _language{ nullptr };

protected:
    static void _bind_methods();

public:
    MyScript();

    bool _editor_can_reload_from_file() override;
    void* _placeholder_instance_create(Object* p_object) const override;
    void _placeholder_erased(void* p_placeholder) override;
    bool _is_placeholder_fallback_enabled() const override;
    bool placeholder_has(Object* p_object) const;
    void* _instance_create(Object* p_object) const override;
    bool _instance_has(Object* p_object) const override;
    bool _can_instantiate() const override;
    Ref<Script> _get_base_script() const override;
    bool _inherits_script(const Ref<Script>& p_script) const override;
    StringName _get_global_name() const override;
    StringName _get_instance_base_type() const override;
    bool _has_source_code() const override;
    String _get_source_code() const override;
    void _set_source_code(const String& p_code) override;
    Error _reload(bool p_keep_state) override;
    TypedArray<Dictionary> _get_documentation() const override;
    bool _has_static_method(const StringName& p_method) const override;
    bool _has_method(const StringName& p_method) const override;
    Dictionary _get_method_info(const StringName& p_method) const override;
    TypedArray<Dictionary> _get_script_method_list() const override;
    TypedArray<Dictionary> _get_script_property_list() const override;
    bool _is_tool() const override;
    bool _is_valid() const override;
    ScriptLanguage* _get_language() const override;
    bool _has_script_signal(const StringName& p_signal) const override;
    TypedArray<Dictionary> _get_script_signal_list() const override;
    bool _has_property_default_value(const StringName& p_property) const override;
    Variant _get_property_default_value(const StringName& p_property) const override;
    void _update_exports() override;
    int32_t _get_member_line(const StringName& p_member) const override;
    Dictionary _get_constants() const override;
    TypedArray<StringName> _get_members() const override;
    Variant _get_rpc_config() const override;
    String _get_class_icon_path() const override;
};

#endif // MY_SCRIPT_H