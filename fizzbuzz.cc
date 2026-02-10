#include <algorithm>
#include <charconv>
#include <format>
#include <iostream>
#include <limits>
#include <print>
#include <ranges>
#include <tuple>


auto
main(int argc, char **argv) noexcept -> int
try
{
    /* clang-format off */
    if (argc != 2) throw std::format("usage: {} <uint>", *argv);

    std::uint64_t last_value {};
    if (std::string_view str { argv[1] };
        std::from_chars(str.begin(), str.end(), last_value).ec != std::errc {})
        throw std::format("invalid uint provided: {}", str);

    if (last_value == std::numeric_limits<std::uint64_t>::max())
        throw std::format("number provided too big: {}", last_value);

    return std::ranges::for_each(
        std::views::iota(1ULL, last_value + 1)
      | std::views::transform([](std::uint64_t n) -> std::tuple<std::uint64_t, bool, bool> { return { n, n % 3 == 0, n % 5 == 0 }; })
      | std::views::transform([](std::tuple<std::uint64_t, bool, bool> t) -> std::pair<std::uint64_t, std::string_view>
                              {
                                    std::pair<bool, bool> p;
                                    std::tie(std::ignore, p.first, p.second) = t;

                                    return { std::get<0>(t), p.first && p.second ? "fizzbuzz" : p.first ? "fizz" : p.second ? "buzz" : "" };
                              })
      | std::views::filter([](std::pair<std::uint64_t, std::string_view> p) -> bool { return !p.second.empty(); }),
        [](auto p)
        {
            std::apply([](auto i, auto s) { std::println("{}: {}", i, s); }, std::tuple { std::get<0>(p), std::get<1>(p) });
        }), 0;
    /* clang-format on */
}
catch (std::string &e)
{
    return std::println(std::cerr, "{}", e), 1;
}
