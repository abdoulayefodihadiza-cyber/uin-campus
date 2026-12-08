#include "uincampus/calculs.hpp" // arrondir

void Promotion::inscrire(Etudiant etudiant) {
  if (etudiants_.size() >= effectifMax) {
    throw std::length_error(std::format(
        "{}: effectif maximal atteint ({} étudiants)", nom_, effectifMax));
  }
  if (estInscrit(etudiant.matricule())) {
    throw std::invalid_argument(std::format(
        "Le matricule {} est déjà inscrit en {}", etudiant.matricule(), nom_));
  }
  etudiants_.push_back(std::move(etudiant));
}

auto Promotion::classement() const -> std::vector<LigneClassement> {
  std::vector<const Etudiant *> tries;
  tries.reserve(etudiants_.size());
  for (const Etudiant &e : etudiants_) {
    if (e.aDesResultats()) {
      tries.push_back(&e);
    }
  }
  std::ranges::stable_sort(tries, [](const Etudiant *a, const Etudiant *b) {
    return a->moyenne() > b->moyenne();
  });

  std::vector<LigneClassement> lignes;
  lignes.reserve(tries.size());
  for (std::size_t i{0}; i < tries.size(); ++i) {
    const bool exAequo = i > 0 && arrondir(tries[i]->moyenne()) ==
                                      arrondir(tries[i - 1]->moyenne());
    const int rang = exAequo ? lignes.back().rang : static_cast<int>(i) + 1;
    lignes.push_back(LigneClassement{.rang = rang, .etudiant = tries[i]});
  }
  return lignes;
}
