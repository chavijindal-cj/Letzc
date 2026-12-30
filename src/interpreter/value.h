
#ifndef LETZC_VALUE_H
#define LETZC_VALUE_H

#include <variant>
#include <string>
#include <cstddef>

using Value = std::variant<double, std::string, bool, std::nullptr_t>;

#endif
