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

#include "my_script.h"
#include "my_script_language.h"
#include "my_script_instance.h"

void MyScript::_bind_methods() {
}

MyScript::MyScript() : _language{ MyScriptLanguage::get_singleton() } {
}

bool MyScript::_editor_can_reload_from_file() {
    return true;
}

void* MyScript::_placeholder_instance_create(Object* p_object) const {
    return nullptr;
}

void MyScript::_placeholder_erased(void* p_placeholder) {
}

bool MyScript::_is_placeholder_fallback_enabled() const {
    return false;
}

bool MyScript::placeholder_has(Object* p_object) const {
    return false;
}

void* MyScript::_instance_create(Object* p_object) const {
    MyScriptInstance* si = memnew(MyScriptInstance(Ref<Script>(this), _language, p_object));
    
    si->_script_instance = GDEXTENSION_SCRIPT_INSTANCE_CREATE(&MyScriptInstance::INSTANCE_INFO, si);

    Variant result;
    GDExtensionCallError err;
    si->call("_init", nullptr, 0, &result, &err);

    return si->_script_instance;
}

bool MyScript::_instance_has(Object* p_object) const {
    return false;
}

bool MyScript::_can_instantiate() const {
    return true;
}

Ref<Script> MyScript::_get_base_script() const {
    return {};
}

bool MyScript::_inherits_script(const Ref<Script>& p_script) const {
    return false;
}

StringName MyScript::_get_global_name() const {
    return "";
}

StringName MyScript::_get_instance_base_type() const {
    return "Node";
}

bool MyScript::_has_source_code() const {
    // No source
    return false;
}

String MyScript::_get_source_code() const {
    return {};
}

void MyScript::_set_source_code(const String& p_code) {
}

Error MyScript::_reload(bool p_keep_state) {
    return OK;
}

TypedArray<Dictionary> MyScript::_get_documentation() const {
    return {};
}

bool MyScript::_has_static_method(const StringName& p_method) const {
    return false;
}

bool MyScript::_has_method(const StringName& p_method) const {
    return false;
}

Dictionary MyScript::_get_method_info(const StringName& p_method) const {
    return {};
}

TypedArray<Dictionary> MyScript::_get_script_method_list() const {
    return {};
}

TypedArray<Dictionary> MyScript::_get_script_property_list() const {
    return {};
}

bool MyScript::_is_tool() const {
    return false;
}

bool MyScript::_is_valid() const {
    return true;
}

ScriptLanguage* MyScript::_get_language() const {
    return _language;
}

bool MyScript::_has_script_signal(const StringName& p_signal) const {
    return false;
}

TypedArray<Dictionary> MyScript::_get_script_signal_list() const {
    return {};
}

bool MyScript::_has_property_default_value(const StringName& p_property) const {
    return false;
}

Variant MyScript::_get_property_default_value(const StringName& p_property) const {
    return {};
}

void MyScript::_update_exports() {
}

int32_t MyScript::_get_member_line(const StringName& p_member) const {
    return -1;
}

Dictionary MyScript::_get_constants() const {
    return {};
}

TypedArray<StringName> MyScript::_get_members() const {
    return {};
}

Variant MyScript::_get_rpc_config() const {
    return Dictionary {};
}

String MyScript::_get_class_icon_path() const {
    return {};
}
