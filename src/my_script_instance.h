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

#ifndef MY_SCRIPT_INSTANCE_H
#define MY_SCRIPT_INSTANCE_H

#include "instance_base.h"

using namespace godot;

class MyScriptInstance : public MyScriptInstanceBase
{
    friend class MyScript;
    friend class MyScriptLanguage;

    Ref<MyScript> _script;                       //! The script this instance represents
    Object* _owner{ nullptr };                  //! The owning object of the script
    MyScriptLanguage* _language{ nullptr };      //! The language the script represents

public:
    static const MyScriptInstanceInfo INSTANCE_INFO;
    
    MyScriptInstance(const Ref<MyScript>& p_script, MyScriptLanguage* p_language, Object* p_owner);

    ~MyScriptInstance() override;

    bool set(const StringName& p_name, const Variant& p_value, PropertyError* r_err) override;
    bool get(const StringName& p_name, Variant& p_value, PropertyError* r_err) override;
    GDExtensionPropertyInfo* get_property_list(uint32_t* r_count) override;
    Variant::Type get_property_type(const StringName& p_name, bool* r_is_valid) const override;
    bool has_method(const StringName& p_name) const override;
    Object* get_owner() const override;
    Ref<MyScript> get_script() const override;
    ScriptLanguage* get_language() const override;
    bool is_placeholder() const override;

    bool property_can_revert(const StringName& p_name);
    bool property_get_revert(const StringName& p_name, Variant* r_ret);
    void call(const StringName& p_method, const Variant* const* p_args, GDExtensionInt p_arg_count, Variant* r_return, GDExtensionCallError* r_err);
    void notification(int32_t p_what, bool p_reversed);
    void to_string(GDExtensionBool* r_is_valid, String* r_out);
};

#endif  // MY_SCRIPT_INSTANCE_H