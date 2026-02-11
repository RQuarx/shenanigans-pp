#include <bits/stdc++.h>


auto
main(int argc, char **argv) -> int
try
{
    /* clang-format off */
    argc < 2 ? throw std::format("usage: {} <int>...", *argv)
             : throw std::to_string(
        [range { std::views::iota(1, argc)
               | std::views::transform(
                   [argv](int n) -> std::expected<std::int64_t, int>
                   {
                       if (std::pair<std::string_view, std::int64_t> val { argv[n], 0 };
                           std::from_chars(val.first.begin(),
                                           val.first.end(), val.second).ec == std::errc {})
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
               | std::views::transform([](auto val) { return *val; }) }
        ]() mutable { return std::accumulate(range.begin(), range.end(), 0LL); }());
    /* clang-format on */
}
catch (std::string &e)
{
    return e.contains(':') ? (std::println(std::cerr, "{}", e), 1)
                           : (std::println("{}", e), 0);
}
