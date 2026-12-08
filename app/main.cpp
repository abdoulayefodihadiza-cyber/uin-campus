[[nodiscard]] uin::Matricule
saisirMatricule(uin::Matricule::Generateur &generateur) {
  while (true) {
    const std::string saisie =
        uin::lireTexte("  Matricule (Entrée = attribution automatique) : ");
    if (saisie.empty()) {
      uin::Matricule attribue = generateur.suivant();
      std::println("  -> matricule attribué : {}", attribue.texte());
      return attribue;
    }
    if (uin::Matricule::estValide(saisie)) {
      return uin::Matricule{saisie};
    }
    std::println("  Format attendu : {}-AAAA-NNN (ex. {}-2026-001)",
                 uin::Matricule::prefixe, uin::Matricule::prefixe);
  }
}

void afficherClassement(const uin::Promotion &promotion) {
  std::println("\n{:=<64}", "");
  std::println("Classement — {} ({} étudiant(s))", promotion.nom(),
               promotion.effectif());
  std::println("{:=<64}", "");
  for (const auto &[rang, etudiant] : promotion.classement()) {
    std::println("{:>3}. {:<32} {:>6.2f} {}", rang, etudiant->nomComplet(),
                 uin::arrondir(etudiant->moyenne()),
                 uin::libelle(etudiant->mention()));
  }
}

// À intégrer dans main() avant la saisie des étudiants :
// const int annee = uin::lireEntier("Année d'inscription (2000 à 2100) : ",
// 2000, 2100); uin::Matricule::Generateur generateur{annee}; puis dans la
// boucle : .matricule = saisirMatricule(generateur),
