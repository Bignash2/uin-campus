#pragma once

#include <string>
#include <vector>

enum class TypeOperation
{
    Recharge,
    Paiement
};

struct Operation
{
    TypeOperation type;
    int montant;
    std::string libelle;
    int soldeApres;
};

class CarteCampus
{
private:
    std::string numero_;
    std::string matricule_;
    int solde_;
    bool bloquee_;
    std::vector<Operation> historique_;

public:
    CarteCampus(
        const std::string& numero,
        const std::string& matricule
    );

    void recharger(int montant);

    bool payer(
        int montant,
        const std::string& libelle
    );

    void bloquer();

    void debloquer();

    std::string numero() const;
    std::string matricule() const;
    int solde() const;
    bool estBloquee() const;

    const std::vector<Operation>& historique() const;
};