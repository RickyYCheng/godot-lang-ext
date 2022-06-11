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

#include "register_types.h"

#include <gdextension_interface.h>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/resource_loader.hpp>

#include "my_script.h"
#include "my_script_loader.h"
#include "my_script_language.h"

using namespace godot;

static MyScriptLanguage* script_language = nullptr;
static MyScriptLoader* loader = nullptr;

void gdextension_initialize(ModuleInitializationLevel p_level)
{
	if (p_level == godot::MODULE_INITIALIZATION_LEVEL_SCENE)
	{
		GDREGISTER_INTERNAL_CLASS(MyScriptLanguage);
		GDREGISTER_INTERNAL_CLASS(MyScriptLoader);

		GDREGISTER_CLASS(MyScript);

		script_language = memnew(MyScriptLanguage);
    	Engine::get_singleton()->register_script_language(script_language);

		loader = memnew(MyScriptLoader);
		ResourceLoader::get_singleton()->add_resource_format_loader(loader);
	}
}

void gdextension_terminate(ModuleInitializationLevel p_level)
{
	if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE)
	{
		if (loader) {
			ResourceLoader::get_singleton()->remove_resource_format_loader(loader);
			memdelete(loader);
		}
		if (script_language) {
			Engine::get_singleton()->unregister_script_language(script_language);
			memdelete(script_language);
		}
	}
}

extern "C"
{
	GDExtensionBool GDE_EXPORT gdextension_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization)
	{
		GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

		init_obj.register_initializer(gdextension_initialize);
		init_obj.register_terminator(gdextension_terminate);
		init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

		return init_obj.init();
	}
}
