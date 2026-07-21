#include <hhl_kit/str_convert.hpp>
#include <iostream>

int main() {
    auto res = hhl_kit::str_to_int("135");
    if (res.is_ok()) {
        std::cout << res.unwrap() << '\n';
    }
    return 0;
}