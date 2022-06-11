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

#ifndef MY_SCRIPT_LOADER_H
#define MY_SCRIPT_LOADER_H

#include <godot_cpp/classes/resource_format_loader.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include "my_script.h" // 包含你的 MyScript 类定义

using namespace godot;

class MyScriptLoader : public ResourceFormatLoader {
    GDCLASS(MyScriptLoader, ResourceFormatLoader);

protected:
    static void _bind_methods() {}

public:
    // 返回识别的扩展名（不含.）
    PackedStringArray _get_recognized_extensions() const override;

    // 检查路径是否匹配脚本扩展名
    bool _recognize_path(const String& p_path, const StringName& p_type) const override;

    // 检查是否支持指定资源类型
    bool _handles_type(const StringName& p_type) const override;

    // 获取资源类型（返回 MyScript 类名）
    String _get_resource_type(const String& p_path) const override;

    // 加载资源的核心方法
    Variant _load(const String& p_path, const String& p_original_path, bool p_use_sub_threads, int32_t p_cache_mode) const override;

    // 可选：处理资源依赖（如果脚本有外部引用）
    PackedStringArray _get_dependencies(const String& p_path, bool p_add_types) const override;
    Error _rename_dependencies(const String& p_path, const Dictionary& p_renames) const override;
};

#endif // MY_SCRIPT_LOADER_H