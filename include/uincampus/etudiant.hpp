#include "uincampus/matricule.hpp"

struct Identite {
  Matricule matricule; // type fort: un matricule est forcément bien formé
  std::string nom;
  std::string prenom;
};

class Etudiant {
public:
  [[nodiscard]] const std::string &matricule() const {
    return identite_.matricule.texte();
  }
};
