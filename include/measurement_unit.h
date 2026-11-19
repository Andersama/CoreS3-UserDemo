#pragma once

namespace measurement {
    template<typename C>
    struct category {
        uint32_t scale;
    };

    struct distance;
    struct time;
    struct area;
    struct volume;

    struct category<distance>;
    struct category<time>;
    struct category<area>;
    struct category<volume>;

    template<typename Category,typename Storage=float>
    struct unit {
        Storage  value;
        Category factor;

        template<typename Category2, typename Storage2>
        unit from(unit<Category2, Storage2> metric) {
            if (std::same_as<Category2,T>::value) {
                return value{};
            } else {
                static_assert(std::same_as<Category2,T>::value, "Cannot convert units across categories");
            }
        }
    };
};