class Administratif final : public Personne {
public:
  [[nodiscard]] std::string_view statut() const override {
    return "Personnel administratif";
  }
  // ... le reste inchangé
};
