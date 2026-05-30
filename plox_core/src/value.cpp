#include "Value.hpp"

#include <format>

namespace plox
{
	// anonymous namespace forces internal linkage - resharper
	namespace
	{
		// helper type for the visitor
		template <class... Ts>
		struct Overloads : Ts...
		{
			using Ts::operator()...;
		};
	}

	// uses visitor pattern to stringify literal variant as per type
	std::ostream& operator<<(std::ostream& out, const literal& the_literal)
	{
		const auto visitor = Overloads{
			[](const std::monostate&) { return std::string("nil"); },
			[](const std::string& str) { return str; },
			[](const double& dbl) { return std::format("{}", dbl); },
			[](const bool& boolean) { return std::string(boolean ? "true" : "false"); }
		};
		return out << std::visit(visitor, the_literal);
	}
}
