#pragma once
#include <string>
#include <variant>


namespace plox
{
	// lox literals - replaces using generic "Object" type in Java
	using literal = std::variant<std::monostate, std::string, double, bool>;

	// replaces Java toString()
	std::ostream& operator<<(std::ostream& out, const literal& the_literal);
}
