#pragma once

#ifdef TDF_CLANGD

// clangd can check save calls without instantiating GCC's reflection code.
#define TDF_SAVE_FIELD(Type, field) &Type::field

namespace saves {
template <auto... Excluded, class Archive, class T>
void archiveMutableFields(Archive& archive, T& object);
}

#else

#include <meta>
#include <type_traits>
#include <RmlUi/Core/Vector3.h>

#define TDF_SAVE_FIELD(Type, field) ^^Type::field

namespace saves {

template <std::meta::info... Excluded, class Archive, class T>
void archiveMutableFields(Archive& archive, T& object) {
    template for (constexpr auto member : std::define_static_array(
        std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked()))) {
        using Field = typename [:std::meta::type_of(member):];
        if constexpr (!std::is_const_v<Field> && ((member != Excluded) && ...)) {
            auto& value = object.[:member:];
            if constexpr (std::is_same_v<Field, Rml::Vector3<float>>)
                archive(value.x, value.y, value.z);
            else
                archive(value);
        }
    }
}

} // namespace saves

#endif
