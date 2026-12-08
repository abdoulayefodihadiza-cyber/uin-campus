void Etudiant::enregistrerResultat(UE ue, Note note) {
  for (ResultatUE &resultat : resultats_) {
    if (resultat.ue.code() == ue.code()) {
      resultat.note = note;
      return;
    }
  }
  resultats_.push_back(ResultatUE{.ue = std::move(ue), .note = note});
}
