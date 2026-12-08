#include <ostream>

std::ostream &operator<<(std::ostream &flux, const Matricule &m) {
  return flux << m.texte_;
}
