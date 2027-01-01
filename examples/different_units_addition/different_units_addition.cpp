/** @file
 * @brief this example shows that adding quantities with different units is not
 * possible
 */

#include "../../CtUnits/CtUnits.hpp"
#include <iostream>
#include <type_traits>
#include <utility>

namespace
{
template <typename Lhs, typename Rhs, typename = void>
struct CanAdd : std::false_type
{
};

template <typename Lhs, typename Rhs>
struct CanAdd<
    Lhs, Rhs,
    std::void_t<decltype(std::declval<const Lhs&>() +
                         std::declval<const Rhs&>())>> : std::true_type
{
};

template <typename Lhs, typename Rhs>
inline constexpr bool can_add_v = CanAdd<Lhs, Rhs>::value;
} // namespace

int main()
{
    struct Meter
    {
    };
    struct Inch
    {
    };

    using value_type = double;
    using DistanceInMeters =
        ctu::Quantity<value_type, ctu::UdMap<ctu::UnitDimension<Meter, 1>>>;

    using DistanceInInches =
        ctu::Quantity<value_type, ctu::UdMap<ctu::UnitDimension<Inch, 1>>>;

    const auto dist_a = DistanceInInches(123.0);
    const auto dist_b = DistanceInMeters(321.0);
    const auto dist_c = DistanceInMeters(100.0);

    // Adding quantities with different units does not compile:
    // const auto invalid_sum = dist_a + dist_b;
    static_assert(!can_add_v<DistanceInInches, DistanceInMeters>);
    static_assert(!can_add_v<DistanceInMeters, DistanceInInches>);

    // Adding quantities with the same unit is valid:
    static_assert(can_add_v<DistanceInMeters, DistanceInMeters>);
    const DistanceInMeters total_meters = dist_b + dist_c;

    std::cout << dist_a.get_value() << " inches cannot be added to "
              << dist_b.get_value() << " meters; " << dist_b.get_value()
              << " + " << dist_c.get_value() << " = "
              << total_meters.get_value() << " meters\n";
    return 0;
}
