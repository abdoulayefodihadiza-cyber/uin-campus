void afficherReleve(const uin::Etudiant &etudiant) {
  std::println("\n{:=<72}", "");
  std::println("Relevé de notes — {} ({})", etudiant.nomComplet(),
               etudiant.matricule());
  std::println("{:=<72}", "");
  std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef",
               "Crédits", "Note", "Statut");
  std::println("{:-<72}", "");
  for (const auto &[ue, note] : etudiant.resultats()) {
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue.code(),
                 ue.intitule(), ue.coefficient(), ue.credits(), note,
                 note.estValidante() ? "Validée" : "Non validée");
  }
  std::println("{:-<72}", "");
  if (etudiant.aDesResultats()) {
    const auto &meilleur = etudiant.meilleurResultat();
    std::println("Moyenne : {:.2f} | Crédits : {} / {} | Mention : {}",
                 uin::arrondir(etudiant.moyenne()), etudiant.creditsObtenus(),
                 etudiant.creditsInscrits(), etudiant.mention());
    std::println("Meilleur résultat : {} ({:.2f})", meilleur.ue.code(),
                 meilleur.note);
  }
}
struct UEPlanifiee {
  uin::UE ue;
  std::unique_ptr<uin::ModeEvaluation>
      evaluation; // possède un mode de type quelconque
};

[[nodiscard]] std::unique_ptr<uin::ModeEvaluation> saisirModeEvaluation() {
  std::println("  Mode d'évaluation : 1. Examen seul  2. Contrôle continu + "
               "examen  3. Moyenne de devoirs");
  switch (uin::lireEntier("  Choix (1 à 3) : ", 1, 3)) {
  case 1:
    return std::make_unique<uin::ExamenSeul>();
  case 2: {
    const int pourcentage = uin::lireEntier(
        "  Poids du contrôle continu en % (10 à 90) : ", 10, 90);
    return std::make_unique<uin::ControleContinuEtExamen>(pourcentage / 100.0);
  }
  default: {
    const int nombre =
        uin::lireEntier("  Nombre de devoirs (2 à 10) : ", 2, 10);
    return std::make_unique<uin::MoyenneDesDevoirs>(nombre);
  }
  }
}

[[nodiscard]] uin::Note saisirNoteFinale(const UEPlanifiee &planifiee) {
  const auto &[ue, evaluation] = planifiee;
  std::vector<uin::Note> epreuves;
  epreuves.reserve(evaluation->nombreEpreuves());
  for (std::size_t k{0}; k < evaluation->nombreEpreuves(); ++k) {
    epreuves.emplace_back(uin::lireNote(
        std::format("  {} {} : ", ue.code(), evaluation->libelleEpreuve(k))));
  }
  return evaluation->noteFinale(
      epreuves); // liaison dynamique : le calcul du bon mode
}

void afficherSignataire(std::string_view role, const uin::Personne &personne) {
  std::println("{:<26}{} ({})", role, personne.nomComplet(), personne.statut());
}

void afficherAnnuaire(std::span<const uin::Personne *const> personnes) {
  std::println("\n{:=<64}", "");
  std::println("Annuaire ({} personnes)", personnes.size());
  std::println("{:=<64}", "");
  for (const uin::Personne *p : personnes) {
    std::println("{:<26}{}", p->statut(), p->nomComplet()); // liaison dynamique
  }
}
// 1. Programme du semestre : UE et modes d'évaluation
const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
std::vector<UEPlanifiee> programme;
programme.reserve(static_cast<std::size_t>(nbUE));
for (int i{1}; i <= nbUE; ++i) {
  programme.push_back(UEPlanifiee{saisirUE(i), saisirModeEvaluation()});
}

std::println("\nProgramme du semestre :");
for (const auto &[ue, evaluation] : programme) {
  std::println("  {:<8} {:<30} {}", ue.code(), ue.intitule(),
               evaluation->description());
}

// 2. Étudiants : saisie des notes d'épreuves, calcul de la note finale de
// chaque UE
// ... identité : inchangée
for (const UEPlanifiee &planifiee : programme) {
  etudiant.enregistrerResultat(planifiee.ue, saisirNoteFinale(planifiee));
}
// ... inscription : inchangée

// 3. Relevés, classement, puis annuaire
// ... relevés et classement : inchangés
std::vector<const uin::Personne *> annuaire{&responsable, &agent};
for (const uin::Etudiant &e : promotion.etudiants()) {
  annuaire.push_back(&e);
}
afficherAnnuaire(annuaire);
