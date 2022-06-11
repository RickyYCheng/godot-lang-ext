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

#include "my_script_loader.h"
#include <godot_cpp/classes/project_settings.hpp>

PackedStringArray MyScriptLoader::_get_recognized_extensions() const {
    // 注册扩展名 "mys"（无需加.）
    return Array::make("mys");
}

bool MyScriptLoader::_recognize_path(const String& p_path, const StringName& p_type) const {
    // 检查路径是否以 .mys 结尾
    return p_path.ends_with(".mys");
}

bool MyScriptLoader::_handles_type(const StringName& p_type) const {
    // 声明支持 MyScript 类型
    return p_type == MyScript::get_class_static();
}

String MyScriptLoader::_get_resource_type(const String& p_path) const {
    // 当路径符合扩展名时，返回 MyScript 类名
    if (_recognize_path(p_path, StringName())) {
        return MyScript::get_class_static();
    }
    return "";
}

Variant MyScriptLoader::_load(const String& p_path, const String& p_original_path, bool p_use_sub_threads, int32_t p_cache_mode) const {
    // 打开文件（支持压缩文件）
    Ref<FileAccess> file = FileAccess::open_compressed(p_path, FileAccess::READ);
    if (!file.is_valid()) {
        // 尝试非压缩方式打开
        file = FileAccess::open(p_path, FileAccess::READ);
    }
    ERR_FAIL_COND_V_MSG(!file.is_valid(), Variant(), "无法打开脚本文件: " + p_path);

    // 读取文件内容（根据你的脚本格式解析，这里以文本为例）
    String script_content = file->get_as_text();

    // 创建 MyScript 实例
    Ref<MyScript> script;
    script.instantiate();

    // 设置脚本路径和内容（根据你的 MyScript 类实现调整）
    String local_path = ProjectSettings::get_singleton()->localize_path(p_path);
    script->set_path(local_path);
    script->set_source_code(script_content); // 假设 MyScript 有此方法

    return script;
}

PackedStringArray MyScriptLoader::_get_dependencies(const String& p_path, bool p_add_types) const {
    // 若脚本有外部资源依赖，在此解析并返回依赖路径
    // 示例：如果脚本引用了其他资源，需要在这里列出
    return PackedStringArray();
}

Error MyScriptLoader::_rename_dependencies(const String& p_path, const Dictionary& p_renames) const {
    // 当依赖资源路径被重命名时，更新脚本内的引用
    // 简单实现可返回 OK，复杂场景需修改脚本文件内容
    return OK;
}