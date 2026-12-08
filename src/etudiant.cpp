#include <algorithm>

const ResultatUE &Etudiant::meilleurResultat() const {
  assert(aDesResultats() && "Etudiant::meilleurResultat(): aucun résultat");
  return *std::ranges::max_element(resultats_, {}, &ResultatUE::note);
}

// Dans le constructeur :
// throw std::invalid_argument(std::format(
//     "Étudiant {} : le nom et le prénom sont obligatoires",
//     identite_.matricule));
