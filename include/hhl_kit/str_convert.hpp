#ifndef STR_CONVERT_HPP
#define STR_CONVERT_HPP

#include <hhl_kit/result_type.hpp>
#include <string>

namespace hhl_kit {

Result<int> str_to_int(const std::string& number);
Result<double> str_to_double(const std::string& number);

} // namespace hhl_kit

#endif
