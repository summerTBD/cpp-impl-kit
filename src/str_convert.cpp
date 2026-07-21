#include <hhl_kit/str_convert.hpp>
#include <limits>

namespace hhl_kit {

Result<int> str_to_int(const std::string& number) {
    using Kind = Result<int>::Kind;
    if (number.empty()) {
        return {0, Kind::ERR};
    }

    const int MAX_INT = std::numeric_limits<int>::max();
    const int MIN_INT = std::numeric_limits<int>::min();

    bool negative = false;
    size_t i = 0;

    if (number[0] == '-') {
        negative = true;
        i = 1;
        if (number.size() == 1) {
            return {0, Kind::ERR};
        }
    }

    int rev = 0;
    for (; i < number.size(); ++i) {
        char x = number[i];
        if (x < '0' || x > '9') {
            return {0, Kind::ERR};
        }

        int digit = x - '0';

        if (negative) {
            if (rev < (MIN_INT + digit) / 10) {
                return {0, Kind::ERR};
            }
            rev = rev * 10 - digit;
        } else {
            if (rev > (MAX_INT - digit) / 10) {
                return {0, Kind::ERR};
            }
            rev = rev * 10 + digit;
        }
    }

    return {rev, Kind::OK};
}

Result<double> str_to_double(const std::string& number) {
    using Kind = Result<double>::Kind;
    if (number.empty()) {
        return {0.0, Kind::ERR};
    }

    size_t i = 0;
    bool negative = false;

    if (number[i] == '-') {
        negative = true;
        i = 1;
        if (number.size() == 1) {
            return {0.0, Kind::ERR};
        }
    }

    double ans = 0.0;
    bool has_digit = false;

    const double MAX_DOUBLE = std::numeric_limits<double>::max();

    for (; i < number.size() && number[i] != '.'; ++i) {
        char x = number[i];
        if (x < '0' || x > '9') {
            return {0.0, Kind::ERR};
        }

        int digit = x - '0';
        if (ans > (MAX_DOUBLE - digit) / 10.0) {
            return {0.0, Kind::ERR};
        }
        ans = ans * 10.0 + digit;
        has_digit = true;
    }

    if (i < number.size() && number[i] == '.') {
        ++i;
        double frac = 0.0;
        double divisor = 1.0;

        for (; i < number.size(); ++i) {
            char x = number[i];
            if (x < '0' || x > '9') {
                return {0.0, Kind::ERR};
            }

            int digit = x - '0';
            if (frac > (MAX_DOUBLE - digit) / 10.0 || divisor > MAX_DOUBLE / 10.0) {
                return {0.0, Kind::ERR};
            }

            frac = frac * 10.0 + digit;
            divisor *= 10.0;
            has_digit = true;
        }

        ans += frac / divisor;
    }

    if (!has_digit) {
        return {0.0, Kind::ERR};
    }

    if (negative) {
        ans = -ans;
    }

    return {ans, Kind::OK};
}

} // namespace hhl_kit
