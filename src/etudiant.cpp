Etudiant::Etudiant(Identite identite) : identite_{std::move(identite)} {
  if (identite_.nom.empty() || identite_.prenom.empty()) {
    throw std::invalid_argument(
        std::format("Étudiant {} : le nom et le prénom sont obligatoires",
                    identite_.matricule.texte()));
  }
}
