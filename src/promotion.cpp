const Etudiant *Promotion::chercher(std::string_view matricule) const {
  for (const Etudiant &e : etudiants_) {
    if (e.matricule() == matricule) { // Matricule == string_view
      return &e;
    }
  }
  return nullptr;
}

void Promotion::inscrire(Etudiant etudiant) {
  // vérification de l'effectif inchangée
  if (estInscrit(etudiant.matricule().texte())) {
    throw std::invalid_argument(std::format(
        "Le matricule {} est déjà inscrit en {}", etudiant.matricule(), nom_));
  }
  etudiants_.push_back(std::move(etudiant));
}
