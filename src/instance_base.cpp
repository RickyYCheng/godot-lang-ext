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

#include "instance_base.h"

#include "memory_utils.h"
#include "my_script.h"

#include <godot_cpp/templates/hash_set.hpp>
#include <godot_cpp/templates/local_vector.hpp>

static void add_to_state(GDExtensionConstStringNamePtr p_name, GDExtensionConstVariantPtr p_value, void* p_userdata)
{
    List<Pair<StringName, Variant>>* list = reinterpret_cast<List<Pair<StringName, Variant>>*>(p_userdata);
    list->push_back({ *(const StringName*)p_name, *(const Variant*)p_value });
}

MyScriptInstanceBase::MyScriptInstanceBase()
{
}

MyScriptInstanceBase::~MyScriptInstanceBase()
{
}

void MyScriptInstanceBase::init_instance(MyScriptInstanceInfo& p_info)
{
    // Not all compilers do this automatically
    // If they're not overwritten here or by the derived implementations, null is used
    memset(&p_info, 0, sizeof(MyScriptInstanceInfo));

    p_info.get_property_list_func = [](void* p_self, uint32_t* r_count) -> const GDExtensionPropertyInfo* {
        return ((MyScriptInstanceBase*)p_self)->get_property_list(r_count);
    };

    p_info.free_property_list_func = [](void* p_self, const GDExtensionPropertyInfo* p_list, uint32_t p_count) {
        ((MyScriptInstanceBase*)p_self)->free_property_list(p_list, p_count);
    };

    p_info.get_owner_func = [](void* p_self) {
        return ((MyScriptInstanceBase*)p_self)->get_owner()->_owner;
    };

    p_info.get_property_state_func = [](void* p_self, GDExtensionScriptInstancePropertyStateAdd p_add_func,
                                        void* p_userdata) {
        return ((MyScriptInstanceBase*)p_self)->get_property_state(p_add_func, p_userdata);
    };

    p_info.get_method_list_func = [](void* p_self, uint32_t* r_count) -> const GDExtensionMethodInfo* {
        return ((MyScriptInstanceBase*)p_self)->get_method_list(r_count);
    };

    p_info.free_method_list_func = [](void* p_self, const GDExtensionMethodInfo* p_list, uint32_t p_count) {
        ((MyScriptInstanceBase*)p_self)->free_method_list(p_list, p_count);
    };

    p_info.get_property_type_func = [](void* p_self, GDExtensionConstStringNamePtr p_name,
                                       GDExtensionBool* r_is_valid) -> GDExtensionVariantType {
        return (GDExtensionVariantType)((MyScriptInstanceBase*)p_self)
            ->get_property_type(*(const StringName*)p_name, (bool*)r_is_valid);
    };

    p_info.get_script_func = [](void* p_self) {
        return ((MyScriptInstanceBase*)p_self)->get_script().ptr()->_owner;
    };

    p_info.get_language_func = [](void* p_self) {
        return ((MyScriptInstanceBase*)p_self)->get_language()->_owner;
    };

    p_info.is_placeholder_func = [](void* p_self) -> GDExtensionBool {
        return ((MyScriptInstanceBase*) p_self)->is_placeholder();
    };

}

void MyScriptInstanceBase::get_property_state(GDExtensionScriptInstancePropertyStateAdd p_add_func, void* p_userdata)
{
    uint32_t count = 0;
    GDExtensionPropertyInfo* props = get_property_list(&count);
    for (uint32_t i = 0; i < count; i++)
    {
        StringName* name = (StringName*)props[i].name;
        if (props[i].usage & PROPERTY_USAGE_STORAGE)
        {
            Variant value;
            bool is_valid = get(*name, value);
            if (is_valid)
                p_add_func(name, &value, p_userdata);
        }
    }
    free_property_list(props, count);
}

void MyScriptInstanceBase::get_property_state(List<Pair<StringName, Variant>>& p_list)
{
    get_property_state(add_to_state, &p_list);
}

void MyScriptInstanceBase::free_property_list(const GDExtensionPropertyInfo* p_list, uint32_t p_count) const
{
    if (p_list)
    {
        int size = MemoryUtils::memnew_ptr_size<GDExtensionPropertyInfo>(p_list);
        for (int i = 0; i < size; i++)
            MemoryUtils::free_property_info(p_list[i]);

        MemoryUtils::memdelete_with_size<GDExtensionPropertyInfo>(p_list);
    }
}

GDExtensionMethodInfo* MyScriptInstanceBase::get_method_list(uint32_t* r_count) const
{
    LocalVector<GDExtensionMethodInfo> methods;
    HashSet<StringName> defined;

    const Ref<MyScript> script = get_script();
    if (script.is_valid())
    {
        // TODO: push methods
    }

    int size = methods.size();
    *r_count = size;

    if (size == 0)
        return nullptr;

    GDExtensionMethodInfo* list = MemoryUtils::memnew_with_size<GDExtensionMethodInfo>(size);
    memcpy(list, methods.ptr(), sizeof(GDExtensionMethodInfo) * size);

    return list;
}

void MyScriptInstanceBase::free_method_list(const GDExtensionMethodInfo* p_list, uint32_t p_count) const
{
    if (p_list)
    {
        int size = MemoryUtils::memnew_ptr_size<GDExtensionMethodInfo>(p_list);
        for (int i = 0; i < size; i++)
            MemoryUtils::free_method_info(p_list[i]);
        MemoryUtils::memdelete_with_size<GDExtensionMethodInfo>(p_list);
    }
}

void MyScriptInstanceBase::copy_property(const PropertyInfo& p_property, GDExtensionPropertyInfo& p_dst) const
{
    p_dst.type = GDExtensionVariantType(p_property.type);
    p_dst.name = MemoryUtils::memnew_stringname(p_property.name);
    p_dst.class_name = MemoryUtils::memnew_stringname(p_property.class_name);
    p_dst.hint = p_property.hint;
    p_dst.hint_string = MemoryUtils::memnew_string(p_property.hint_string);
    p_dst.usage = p_property.usage;
}

StringName MyScriptInstanceBase::_get_variable_name_from_path(const StringName& p_property_path) const
{
    const PackedStringArray parts = p_property_path.split("/");
    if (parts.size() == 0)
        return {};

    return parts[parts.size() - 1];
}