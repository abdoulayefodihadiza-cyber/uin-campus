#include <compare>
#include <format>
#include <iosfwd>

namespace uin {

class Matricule {
public:
  // (inchangé)

  /// Ordre alphabétique, donc chronologique par année puis par numéro.
  friend auto operator<=>(const Matricule &,
                          const Matricule &) = default; // strong_ordering
  friend bool operator==(const Matricule &, const Matricule &) = default;

  /// Comparaison directe avec un texte : m == "UIN-2026-001" et "UIN-2026-001"
  /// == m.
  friend bool operator==(const Matricule &m, std::string_view texte) {
    return m.texte_ == texte;
  }

  friend std::ostream &operator<<(std::ostream &flux, const Matricule &m);

private:
  std::string texte_;
};

// class Matricule::Generateur: inchangée

} // namespace uin

template <>
struct std::formatter<uin::Matricule> : std::formatter<std::string_view> {
  auto format(const uin::Matricule &m, std::format_context &ctx) const {
    return std::formatter<std::string_view>::format(m.texte(), ctx);
  }
};
