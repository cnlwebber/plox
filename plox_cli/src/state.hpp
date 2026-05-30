#pragma once

namespace plox::cli
{
	struct RuntimeState
	{
		// bool had_error;
	};

	auto run() -> void;
	auto run_file() -> void;
	auto run_prompt() -> void;
}