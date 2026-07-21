#include <cstdio>
#include <hhl_kit/str_convert.hpp>

int main() {
    auto res = hhl_kit::str_to_double("123.4232");
    double x = res.unwrap_or(0.0);
    printf("%lf\n", x);
    return 0;
}