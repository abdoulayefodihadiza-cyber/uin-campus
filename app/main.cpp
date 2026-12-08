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
