#ifndef RESULT_TYPE
#define RESULT_TYPE

#include <stdexcept>
#include <string>

namespace hhl_kit {

namespace detail {
enum class Kind : int {
    // 运行中没有发生错误或者故意忽略错误
    OK,
    // 运行中发生错误
    ERR,
    // 空指针可选,虽然有智能指针不需要NONE
    NONE
};
} // namespace detail

template <typename Type>
struct Result {
    using Kind = detail::Kind;

    Type data;
    Kind kind;

    bool is_ok() const { return kind == Kind::OK; }
    bool is_err() const { return kind == Kind::ERR; }

    Type unwrap() const {
        if (kind != Kind::OK) {
            // 注意你必须保证你已经解决内存泄露问题
            throw std::runtime_error("unwrap() called on non-OK result");
        }
        return data;
    }

    Type unwrap_or(const Type default_value) const {
        if (kind != Kind::OK) {
            return default_value;
        }
        return data;
    }

    Type expect(const std::string& msg) const {
        if (kind != Kind::OK) {
            // 注意你必须保证你已经解决内存泄露问题
            throw std::runtime_error(msg);
        }
        return data;
    }
};

} // namespace hhl_kit

#endif