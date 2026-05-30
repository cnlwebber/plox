#pragma once
#include <string>
#include <variant>
#include <iosfwd>


namespace plox
{
	// lox literals - replaces using generic "Object" type in Java
	using literal = std::variant<std::monostate, std::string, double, bool>;

	// replaces Java toString()
	auto operator<<(std::ostream& out, const literal& the_literal) -> std::ostream&;
}
