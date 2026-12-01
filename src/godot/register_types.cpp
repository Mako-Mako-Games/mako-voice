#include "register_types.hpp"

#include "makovoice_codec.hpp"
#include "makovoice_resampler.hpp"
#include "voice_capture_pipeline.hpp"
#include "voice_stream.hpp"

#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_makovoice(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	ClassDB::register_class<MakoVoiceEncoder>();
	ClassDB::register_class<MakoVoiceDecoder>();
	ClassDB::register_class<MakoVoiceResampler>();
	ClassDB::register_class<VoiceStream>();
	ClassDB::register_class<VoiceStreamPlayback>();
	ClassDB::register_class<VoiceCapturePipeline>();
}

void uninitialize_makovoice(ModuleInitializationLevel p_level) {
}

extern "C" {
GDExtensionBool GDE_EXPORT makovoice_init(
		GDExtensionInterfaceGetProcAddress p_get_proc_address,
		GDExtensionClassLibraryPtr p_library,
		GDExtensionInitialization *r_initialization) {
	GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
	init_obj.register_initializer(initialize_makovoice);
	init_obj.register_terminator(uninitialize_makovoice);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);
	return init_obj.init();
}
}
