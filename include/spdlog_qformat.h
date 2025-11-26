#pragma once

#include "spdlog_inc.h"  // IWYU pragma: keep

#if __has_include(<QString>)

    #include <string>

    #include <QString>
    #include <QVariant>
    #include <format>
    #include <QByteArray>
    #include <QMetaEnum>

// 为spdlog的fmt提供QString的格式化支持
template <>
struct fmt::formatter<QString> {
    constexpr auto parse(format_parse_context& ctx) -> decltype(ctx.begin()) { return ctx.end(); }

    template <typename FormatContext>
    auto format(const QString& str, FormatContext& ctx) const -> decltype(ctx.out()) {
        return fmt::format_to(ctx.out(), "{}", qUtf8Printable(str));
    }
};

// 为spdlog的fmt提供QVariant的格式化支持
template <>
struct fmt::formatter<QVariant> {
    constexpr auto parse(fmt::format_parse_context& ctx) -> decltype(ctx.begin()) {
        return ctx.end();
    }
    auto format(const QVariant& var, fmt::format_context& ctx) const -> decltype(ctx.out()) {
        if (!var.isValid()) {
            return fmt::format_to(ctx.out(), "<invalid>");
        }
        if (var.isNull()) {
            return fmt::format_to(ctx.out(), "<null>");
        }
        const QString str = var.toString();
        return fmt::format_to(ctx.out(), "{}", qUtf8Printable(str));
    }
};

template <>
struct fmt::formatter<QByteArray> {
    constexpr auto parse(fmt::format_parse_context& ctx) -> decltype(ctx.begin()) {
        return ctx.end();
    }
    auto format(const QByteArray& arr, fmt::format_context& ctx) const -> decltype(ctx.out()) {
        const auto str = arr.toStdString();
        return fmt::format_to(ctx.out(), "{}", str);
    }
};

template <typename T>
struct QtEnumFormatter {
    static_assert(std::is_enum<T>::value, "T must be an enum type");

    template <typename ParseContext>
    constexpr auto parse(ParseContext& ctx) -> decltype(ctx.begin()) {
        return ctx.begin();
    }

    template <typename FormatContext>
    auto format(const T& value, FormatContext& ctx) const -> decltype(ctx.out()) {
        const QMetaEnum metaEnum = QMetaEnum::fromType<T>();
        const char* key = metaEnum.valueToKey(static_cast<int>(value));
        if (key) {
            return fmt::format_to(ctx.out(), "{}", key);
        } else {
            return fmt::format_to(ctx.out(), "{}({})", metaEnum.name(), static_cast<int>(value));
        }
    }
};

// 为std::format提供QString的格式化支持
template <>
struct std::formatter<QString> : public std::formatter<std::string> {
    auto format(const QString& str, std::format_context& ctx) const {
        return std::formatter<std::string>::format(str.toStdString(), ctx);
    }
};

// 为std::format提供QVariant的格式化支持
template <>
struct std::formatter<QVariant> {
    constexpr auto parse(std::format_parse_context& ctx) -> std::format_parse_context::iterator {
        return ctx.end();
    }

    auto format(const QVariant& var, std::format_context& ctx) const
        -> std::format_context::iterator {
        return std::format_to(ctx.out(), "{}", var.toString().toStdString());
    }
};

#endif  // __has_include(<QString>)
