class Etudiant : public Personne {
public:
  [[nodiscard]] std::string_view statut() const override { return "Étudiant"; }
  // ... le reste inchangé
};
