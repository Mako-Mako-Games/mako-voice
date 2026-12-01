#include "makovoice_resampler.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include <cstring>

using namespace godot;

void MakoVoiceResampler::_bind_methods() {
	ClassDB::bind_method(D_METHOD("initialize", "from_rate", "to_rate", "channels", "quality"), &MakoVoiceResampler::initialize, DEFVAL(1), DEFVAL(5));
	ClassDB::bind_method(D_METHOD("resample", "input"), &MakoVoiceResampler::resample);
	ClassDB::bind_method(D_METHOD("destroy"), &MakoVoiceResampler::destroy);
	ClassDB::bind_method(D_METHOD("get_from_rate"), &MakoVoiceResampler::get_from_rate);
	ClassDB::bind_method(D_METHOD("get_to_rate"), &MakoVoiceResampler::get_to_rate);
	ClassDB::bind_method(D_METHOD("get_channels"), &MakoVoiceResampler::get_channels);
}

void MakoVoiceResampler::initialize(int p_from_rate, int p_to_rate, int p_channels, int p_quality) {
	const int error = resampler.init(p_from_rate, p_to_rate, p_channels, p_quality);
	if (error != RESAMPLER_ERR_SUCCESS) {
		UtilityFunctions::push_error("MakoVoiceResampler: failed to initialize: ", makovoice::Resampler::error_string(error));
	}
}

PackedFloat32Array MakoVoiceResampler::resample(const PackedFloat32Array &p_input) {
	PackedFloat32Array result;
	if (!resampler.is_initialized()) {
		UtilityFunctions::push_error("MakoVoiceResampler: not initialized.");
		return result;
	}
	if (p_input.size() % resampler.get_channels() != 0) {
		UtilityFunctions::push_error("MakoVoiceResampler: input size ", p_input.size(), " is not a multiple of ", resampler.get_channels(), " channels.");
		return result;
	}

	const int error = resampler.process(p_input.ptr(), p_input.size() / resampler.get_channels(), output);
	if (error != RESAMPLER_ERR_SUCCESS) {
		UtilityFunctions::push_error("MakoVoiceResampler: resample failed: ", makovoice::Resampler::error_string(error));
		return result;
	}
	result.resize(static_cast<int64_t>(output.size()));
	if (!output.empty()) {
		std::memcpy(result.ptrw(), output.data(), output.size() * sizeof(float));
	}
	return result;
}

void MakoVoiceResampler::destroy() {
	resampler.release();
}

int MakoVoiceResampler::get_from_rate() const {
	return resampler.get_from_rate();
}

int MakoVoiceResampler::get_to_rate() const {
	return resampler.get_to_rate();
}

int MakoVoiceResampler::get_channels() const {
	return resampler.get_channels();
}
