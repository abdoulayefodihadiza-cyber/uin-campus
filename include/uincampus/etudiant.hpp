[[nodiscard]] const Matricule &matricule() const { return identite_.matricule; }

/// Résultat dont la note est la plus haute (le premier en cas d'égalité).
/// @pre aDesResultats()
[[nodiscard]] const ResultatUE &meilleurResultat() const;
