#include <ostream>

namespace uin {

// constructeur et depuisBareme: inchangés

std::ostream &operator<<(std::ostream &flux, const Note &note) {
  return flux << note.valeur_;
}

namespace litteraux {

Note operator""_note(long double valeur) {
  return Note{static_cast<double>(valeur)};
}

Note operator""_note(unsigned long long valeur) {
  return Note{static_cast<double>(valeur)};
}

} // namespace litteraux

} // namespace uin
