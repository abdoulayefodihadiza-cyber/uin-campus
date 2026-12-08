#include <format>

// À placer à la fin de include/uincampus/regles.hpp, après l'espace de noms uin
// :
template <>
template <>
struct std::formatter<uin::Mention> : std::formatter<std::string_view> {
  auto format(uin::Mention mention, std::format_context &ctx) const {
    return std::formatter<std::string_view>::format(uin::libelle(mention), ctx);
  }
};
