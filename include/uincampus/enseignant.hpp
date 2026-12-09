class Enseignant : public Personne {
public:
  /// Nom précédé du titre (« Dr Ibrahim Garba »).
  [[nodiscard]] std::string nomComplet() const override;
  [[nodiscard]] std::string_view statut() const override {
    return "Enseignant";
  }
  // ... le reste inchangé
};
