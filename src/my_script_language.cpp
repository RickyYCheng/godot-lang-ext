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

#include "my_script_language.h"

MyScriptLanguage* MyScriptLanguage::_singleton = nullptr;

MyScriptLanguage::MyScriptLanguage() {
    _singleton = this;
}

MyScriptLanguage::~MyScriptLanguage() {
    _singleton = nullptr;
}

void MyScriptLanguage::_init() {
}

String MyScriptLanguage::_get_name() const {
    return "MyScript";
}

String MyScriptLanguage::_get_type() const {
    return "MyScript";
}

String MyScriptLanguage::_get_extension() const {
    return "mys";
}

PackedStringArray MyScriptLanguage::_get_recognized_extensions() const {
    return Array::make("mys");
}

bool MyScriptLanguage::_can_inherit_from_file() const {
    return true;
}

bool MyScriptLanguage::_supports_builtin_mode() const {
    return true;
}

bool MyScriptLanguage::_supports_documentation() const {
    return false;
}

bool MyScriptLanguage::_is_using_templates() {
    return false;
}

TypedArray<Dictionary> MyScriptLanguage::_get_built_in_templates(const StringName& p_object) const {
    return {};
}

Ref<Script> MyScriptLanguage::_make_template(const String& p_template, const String& p_class_name, const String& p_base_class_name) const
{
    // NOTE:
    // The p_template argument is the content of the template, set in _get_built_in_templates.
    // Even if the user deselects the template option in the script dialog, this method is called.
    //
    // The p_class_name is derived from the file name.
    // The p_base_class_name is the actor/class type the script inherits from.
    //
    Ref<MyScript> script;
    script.instantiate();

    return script;
}

bool MyScriptLanguage::_overrides_external_editor() {
    return true;
}

Error MyScriptLanguage::_open_in_external_editor(const Ref<Script>& p_script, int32_t p_line, int32_t p_column) {
    // We don't currently support this but return OK to avoid editor errors.
    return OK;
}

String MyScriptLanguage::_validate_path(const String& p_path) const {
    // This is primarily used by the CScriptScript module so that the base filename of a C#
    // file, aka the class name, does not clash with any reserved words as that is not a
    // valid combination. For GDScript and for us, returning "" means that things are okay.
    return "";
}

Dictionary MyScriptLanguage::_validate(const String& p_script, const String& p_path, bool p_validate_functions, bool p_validate_errors, bool p_validate_warnings, bool p_validate_safe_lines) const {
    // Called by ScriptTextEditor::_validate_script, ScriptTextEditor::_validate
    // These cases do not apply to us since we don't use the ScriptTextEditor, so just return valid.
    Dictionary result;
    result["valid"] = true;
    return result;
}

Object* MyScriptLanguage::_create_script() const {
    MyScript* script = memnew(MyScript);
    return script;
}

PackedStringArray MyScriptLanguage::_get_comment_delimiters() const {
    return {};
}

PackedStringArray MyScriptLanguage::_get_string_delimiters() const {
    return {};
}

PackedStringArray MyScriptLanguage::_get_reserved_words() const {
    return {};
}

bool MyScriptLanguage::_has_named_classes() const {
    return false;
}

bool MyScriptLanguage::_is_control_flow_keyword(const String& p_keyword) const {
    return false;
}

void MyScriptLanguage::_add_global_constant(const StringName& p_name, const Variant& p_value) {
}

void MyScriptLanguage::_add_named_global_constant(const StringName& p_name, const Variant& p_value) {
}

void MyScriptLanguage::_remove_named_global_constant(const StringName& p_name) {
}

int32_t MyScriptLanguage::_find_function(const String& p_function_name, const String& p_code) const {
    return -1;
}

String MyScriptLanguage::_make_function(const String& p_class_name, const String& p_function_name, const PackedStringArray& p_function_args) const {
    return {};
}

TypedArray<Dictionary> MyScriptLanguage::_get_public_functions() const {
    return {};
}

Dictionary MyScriptLanguage::_get_public_constants() const {
    // This includes things like PI, TAU, INF, and NAN.
    // Orchestrator does not have anything beyond standard Godot.
    return {};
}

TypedArray<Dictionary> MyScriptLanguage::_get_public_annotations() const {
    // Returns list of annotation MethodInfo values.
    // Orchestrator does not have any.
    return {};
}

String MyScriptLanguage::_auto_indent_code(const String& p_code, int32_t p_from_line, int32_t p_to_line) const {
    // Called by the Script -> Edit -> Indentation -> Auto Indent option
    return {};
}

Dictionary MyScriptLanguage::_lookup_code(const String& p_code, const String& p_symbol, const String& p_path, Object* p_owner) const {
    return {};
}

Dictionary MyScriptLanguage::_complete_code(const String& p_code, const String& p_path, Object* p_owner) const {
    return {};
}

void MyScriptLanguage::_reload_all_scripts() {
}

void MyScriptLanguage::_reload_tool_script(const Ref<Script>& p_script, bool p_soft_reload) {
}

void MyScriptLanguage::_thread_enter() {
}

void MyScriptLanguage::_thread_exit() {
}

void MyScriptLanguage::_profiling_start() {
}

void MyScriptLanguage::_profiling_stop() {
}

void MyScriptLanguage::_frame() {
}

void MyScriptLanguage::_finish() {
}

TypedArray<Dictionary> MyScriptLanguage::_debug_get_current_stack_info() {
    return {};
}

bool MyScriptLanguage::_handles_global_class_type(const String& p_type) const {
    return p_type == _get_type();
}

Dictionary MyScriptLanguage::_get_global_class_name(const String& p_path) const {
    return {};
}
