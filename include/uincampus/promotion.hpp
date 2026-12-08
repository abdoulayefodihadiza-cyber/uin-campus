class Promotion {
public:
  static constexpr std::size_t effectifMax = 200;

  /// Une ligne du classement. Les ex æquo partagent le même rang (1, 2,
  /// 2, 4...).
  struct LigneClassement {
    int rang;
    const Etudiant *etudiant;
  };

  /// @throws std::invalid_argument si le matricule est déjà inscrit
  /// @throws std::length_error si l'effectif maximal est atteint
  void inscrire(Etudiant etudiant);

  /// Étudiants ayant des résultats, du meilleur au moins bon.
  /// Deux moyennes égales au centième près donnent le même rang.
  /// Les pointeurs sont invalidés par toute inscription ou tout retrait.
  [[nodiscard]] std::vector<LigneClassement> classement() const;
};
