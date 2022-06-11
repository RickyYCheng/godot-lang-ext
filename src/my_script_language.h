// Copyright (c) 2023-present Crater Crash Studios LLC and its contributors.
// Modified by 2025-present RickyYC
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

#ifndef MY_SCRIPT_LANGUAGE_H
#define MY_SCRIPT_LANGUAGE_H

#include <godot_cpp/classes/script_language_extension.hpp>

#include "my_script.h"

using namespace godot;

class MyScriptLanguage : public ScriptLanguageExtension {
    GDCLASS(MyScriptLanguage, ScriptLanguageExtension);

private:
    static MyScriptLanguage* _singleton;

protected:
    static void _bind_methods() { }

public:
    static MyScriptLanguage* get_singleton() { return _singleton; }

    MyScriptLanguage();
    ~MyScriptLanguage() override;

    void _init() override;
    String _get_name() const override;
    String _get_type() const override;
    String _get_extension() const override;
    PackedStringArray _get_recognized_extensions() const override;
    bool _can_inherit_from_file() const override;
    bool _supports_builtin_mode() const override;
    bool _supports_documentation() const override;
    bool _is_using_templates() override;
    TypedArray<Dictionary> _get_built_in_templates(const StringName& p_object) const override;
    Ref<Script> _make_template(const String& p_template, const String& p_class_name,
                               const String& p_base_class_name) const override;
    bool _overrides_external_editor() override;
    Error _open_in_external_editor(const Ref<Script>& p_script, int32_t p_line, int32_t p_column) override;
    String _validate_path(const String& p_path) const override;
    Dictionary _validate(const String& p_script, const String& p_path, bool p_validate_functions,
                         bool p_validate_errors, bool p_validate_warnings, bool p_validate_safe_lines) const override;
    Object* _create_script() const override;
    PackedStringArray _get_comment_delimiters() const override;
    PackedStringArray _get_string_delimiters() const override;
    PackedStringArray _get_reserved_words() const override;
    bool _has_named_classes() const override;
    bool _is_control_flow_keyword(const String& p_keyword) const override;
    void _add_global_constant(const StringName& p_name, const Variant& p_value) override;
    void _add_named_global_constant(const StringName& p_name, const Variant& p_value) override;
    void _remove_named_global_constant(const StringName& p_name) override;
    int32_t _find_function(const String& p_function_name, const String& p_code) const override;
    String _make_function(const String& p_class_name, const String& p_function_name,
                          const PackedStringArray& p_function_args) const override;
    
    TypedArray<Dictionary> _get_public_functions() const override;
    Dictionary _get_public_constants() const override;
    TypedArray<Dictionary> _get_public_annotations() const override;
    String _auto_indent_code(const String& p_code, int32_t p_from_line, int32_t p_to_line) const override;
    Dictionary _lookup_code(const String& p_code, const String& p_symbol, const String& p_path,
                            Object* p_owner) const override;
    Dictionary _complete_code(const String& p_code, const String& p_path, Object* p_owner) const override;
    void _reload_all_scripts() override;
    void _reload_tool_script(const Ref<Script>& p_script, bool p_soft_reload) override;
    void _thread_enter() override;
    void _thread_exit() override;
    void _profiling_start() override;
    void _profiling_stop() override;
    void _frame() override;
    void _finish() override;
    
    TypedArray<Dictionary> _debug_get_current_stack_info() override;
    bool _handles_global_class_type(const String& p_type) const override;
    Dictionary _get_global_class_name(const String& p_path) const override;
};

#endif // MY_SCRIPT_LANGUAGE_H