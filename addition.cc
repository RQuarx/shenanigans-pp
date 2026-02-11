#include <ranges>
#include <bits/stdc++.h>


auto
main(int argc, char **argv) -> int
try
{
    /* clang-format off */
    if (argc < 2) throw std::format("usage: {} <int>...", *argv);

    std::int64_t full { 0 };

    std::ranges::for_each(
        std::views::iota(1, argc)
        | std::views::transform(
            [argv](int n) -> std::expected<std::int64_t, int>
            {
                if (std::pair<std::string_view, std::int64_t> val { argv[n], 0 };
                    std::from_chars(val.first.begin(), val.first.end(), val.second).ec == std::errc {})
                        return val.second;
                return std::unexpected { n };
            })
        | std::views::filter(
            [argv](std::expected<std::int64_t, int> val)
            {
                return !val ? throw std::format("invalid number: \"{}\"", argv[val.error()])
                            : *val > 1E12 ? throw std::format("number too big: {}", *val)
                                          : true;
            })
        | std::views::transform([](auto val){ return *val; }),
        [&full](std::int64_t n) mutable
        {
            full += n;
        });

    std::println("{}", full);

    /* clang-format on */
}
catch (std::string &e)
{
    return std::println(std::cerr, "{}", e), 1;
}
