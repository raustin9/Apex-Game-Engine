#pragma once
#include "dimension.h"
#include "traits.h"

#include <cstdint>

namespace apx
{
    template <traits::Numeric N>
    struct Width : Dimension<N>
    {
        explicit constexpr Width(N width) : Dimension<N>(width) {}
    };

    template <traits::Numeric N>
    struct Height : Dimension<N>
    {
        explicit constexpr Height(N height) : Dimension<N>(height) {}
    };

    template <traits::Numeric WidthT, traits::Numeric HeightT = WidthT>
    struct Extent2D
    {
        Width<WidthT>   width;
        Height<HeightT> height;

        template <traits::Numeric RT = float>
        constexpr Dimension<RT>
        aspect_ratio() const noexcept
        {
            return Dimension<RT>(width.template as<RT>().get() / height.get());
        }
    };

    using Extent2D_u32 = Extent2D<std::uint32_t>;
    using Extent2D_i32 = Extent2D<std::int32_t>;
    using Extent2D_f32 = Extent2D<float>;
    using Extent2D_f64 = Extent2D<double>;

    template <traits::Numeric WidthT, traits::Numeric HeightT, traits::Numeric ZT>
    struct Extent3D
    {
        Width<WidthT>   width;
        Height<HeightT> height;
        Dimension<ZT>   z;
    };

    using Width_f32 = Width<float>;
    using Width_f64 = Width<double>;
    using Width_i32 = Width<int32_t>;
    using Width_i64 = Width<int64_t>;
    using Width_u8  = Width<uint8_t>;
    using Width_u16 = Width<uint16_t>;
    using Width_u32 = Width<uint32_t>;
    using Width_u64 = Width<uint64_t>;

    using Height_f32 = Height<float>;
    using Height_f64 = Height<double>;
    using Height_i32 = Height<int32_t>;
    using Height_i64 = Height<int64_t>;
    using Height_u8  = Height<uint8_t>;
    using Height_u16 = Height<uint16_t>;
    using Height_u32 = Height<uint32_t>;
    using Height_u64 = Height<uint64_t>;

    template <traits::Numeric N>
    struct Point2D
    {
        Dimension<N> x;
        Dimension<N> y;

        explicit constexpr Point2D(N x, N y) noexcept : x(x), y(y) {}

        // TODO: math?

        /// @brief Comparison with another Point2D of same numeric type
        [[nodiscard]] bool
        operator==(const Point2D<N> &other) const noexcept
        {
            return x == other.x && y == other.y;
        }
    };

    template <traits::Numeric N>
    struct Point3D
    {
        Dimension<N> x;
        Dimension<N> y;
        Dimension<N> z;

        // TODO: math?
    };

    using Point2D_f32 = Point2D<float>;
    using Point2D_f64 = Point2D<double>;
    using Point2D_i8  = Point2D<std::int8_t>;
    using Point2D_i16 = Point2D<std::int16_t>;
    using Point2D_i32 = Point2D<std::int32_t>;
    using Point2D_i64 = Point2D<std::int64_t>;
    using Point2D_u8  = Point2D<std::uint8_t>;
    using Point2D_u16 = Point2D<std::uint16_t>;
    using Point2D_u32 = Point2D<std::uint32_t>;
    using Point2D_u64 = Point2D<std::uint64_t>;

    using Point2Df = Point2D_f32;
    using Point2Du = Point2D_u32;
    using Point2Di = Point2D_i32;

    template <traits::Numeric N>
    struct Vec2 : Point2D<N>
    {
        using Point2D<N>::Point2D;
    };

    using Vec2f32 = Vec2<float>;
    using Vec2f64 = Vec2<double>;

    using Vec2u32 = Vec2<std::uint32_t>;
    using Vec2u64 = Vec2<std::uint64_t>;
    using Vec2i32 = Vec2<std::int32_t>;
    using Vec2i64 = Vec2<std::int64_t>;

    using Vec2f = Vec2f32;
    using Vec2u = Vec2u32;
    using Vec2i = Vec2i32;
} // namespace apx