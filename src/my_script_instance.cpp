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

#include "my_script_instance.h"

#include "memory_utils.h"
#include "my_script.h"

#include <sstream>

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/mutex_lock.hpp>
#include <godot_cpp/templates/local_vector.hpp>

static MyScriptInstanceInfo init_script_instance_info() {
    MyScriptInstanceInfo info;
    MyScriptInstanceBase::init_instance(info);

    info.set_func = [](void* p_self, GDExtensionConstStringNamePtr p_name,
                       GDExtensionConstVariantPtr p_value) -> GDExtensionBool {
        MyScriptInstanceBase::PropertyError r_error;
        return ((MyScriptInstance*)p_self)->set(*((StringName*)p_name), *(const Variant*)p_value, &r_error);
    };

    info.get_func = [](void* p_self, GDExtensionConstStringNamePtr p_name,
                       GDExtensionVariantPtr p_value) -> GDExtensionBool {
        MyScriptInstanceBase::PropertyError r_error;
        return ((MyScriptInstance*)p_self)->get(*((StringName*)p_name), *(reinterpret_cast<Variant*>(p_value)), &r_error);
    };

    info.has_method_func = [](void* p_self, GDExtensionConstStringNamePtr p_name) -> GDExtensionBool {
        return ((MyScriptInstance*)p_self)->has_method(*((StringName*)p_name));
    };

    info.property_can_revert_func = [](void* p_self, GDExtensionConstStringNamePtr p_name) -> GDExtensionBool {
        return ((MyScriptInstance*)p_self)->property_can_revert(*((StringName*)p_name));
    };

    info.property_get_revert_func = [](void* p_self, GDExtensionConstStringNamePtr p_name,
                                       GDExtensionVariantPtr r_ret) -> GDExtensionBool {
        return ((MyScriptInstance*)p_self)->property_get_revert(*((StringName*)p_name), (Variant*)r_ret);
    };

    info.call_func = [](void* p_self, GDExtensionConstStringNamePtr p_method, const GDExtensionConstVariantPtr* p_args,
                        GDExtensionInt p_argument_count, GDExtensionVariantPtr r_return, GDExtensionCallError* r_error) {
        return ((MyScriptInstance*)p_self)
            ->call(*((StringName*)p_method), (const Variant**)p_args, p_argument_count, (Variant*)r_return, r_error);
    };

    info.notification_func = [](void* p_self, int32_t p_what, GDExtensionBool p_reversed) {
        ((MyScriptInstance*)p_self)->notification(p_what, p_reversed);
    };

    info.free_func = [](void* p_self) {
        memdelete(((MyScriptInstance*)p_self));
    };

    info.refcount_decremented_func = [](void*) -> GDExtensionBool {
        // If false (default), object cannot die
        return true;
    };

    return info;
}

const MyScriptInstanceInfo MyScriptInstance::INSTANCE_INFO = init_script_instance_info();

MyScriptInstance::MyScriptInstance(const Ref<MyScript>& p_script, MyScriptLanguage* p_language, Object* p_owner)
    : _script {p_script}
    , _owner {p_owner}
    , _language {p_language} {
    
}

MyScriptInstance::~MyScriptInstance() {

}

bool MyScriptInstance::set(const StringName& p_name, const Variant& p_value, PropertyError* r_err) {
    return false;
}

bool MyScriptInstance::get(const StringName& p_name, Variant& p_value, PropertyError* r_err) {
    return false;
}

GDExtensionPropertyInfo* MyScriptInstance::get_property_list(uint32_t* r_count) {
    LocalVector<GDExtensionPropertyInfo> infos;
    
    // TODO: pushes to infos

    *r_count = infos.size();
    if (infos.size() == 0)
        return nullptr;

    GDExtensionPropertyInfo* list = MemoryUtils::memnew_with_size<GDExtensionPropertyInfo>(infos.size());
    memcpy(list, infos.ptr(), sizeof(GDExtensionPropertyInfo) * infos.size());
    return list;
}

Variant::Type MyScriptInstance::get_property_type(const StringName& p_name, bool* r_is_valid) const {
    return Variant::Type::NIL;
}

bool MyScriptInstance::has_method(const StringName& p_name) const {
    return false;
}

Object* MyScriptInstance::get_owner() const {
    return _owner;
}

Ref<MyScript> MyScriptInstance::get_script() const {
    return _script;
}

ScriptLanguage* MyScriptInstance::get_language() const {
    return _language;
}

bool MyScriptInstance::is_placeholder() const {
    return false;
}

bool MyScriptInstance::property_can_revert(const StringName& p_name) {
    // Only applicable for Editor
    return false;
}

bool MyScriptInstance::property_get_revert(const StringName& p_name, Variant* r_ret) {
    // Only applicable for Editor
    return false;
}

void MyScriptInstance::notification(int32_t p_what, bool p_reversed) {
    const Array args = Array::make(p_what, p_reversed);
    const Variant** argptrs = (const Variant**)alloca(sizeof(Variant*) * args.size());
    for (int i = 0; i < args.size(); i++)
        argptrs[i] = &args[i];

    GDExtensionCallError error;
    Variant ret;
    call("_notification", argptrs, args.size(), &ret, &error);
}

void MyScriptInstance::to_string(GDExtensionBool* r_is_valid, String* r_out) {
    *r_is_valid = true;

    if (r_out)
    {
        std::stringstream ss;
        ss << "MyScriptInstance[" << _script->get_path().utf8().get_data() << "]:" << std::hex << this;
        *r_out = ss.str().c_str();
    }
}

void MyScriptInstance::call(
    const StringName& p_method, 
    const Variant* const* p_args, 
    GDExtensionInt p_arg_count,
    Variant* r_return, 
    GDExtensionCallError* r_err
) {
    
}
