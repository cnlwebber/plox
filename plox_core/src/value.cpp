#include "Value.hpp"

#include <format>
#include <string>
#include <variant>
#include <ostream> // build fails without this ty resharper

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
	auto operator<<(std::ostream& out, const literal& the_literal) -> std::ostream&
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
