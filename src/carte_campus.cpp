#include "uincampus/carte_campus.hpp"

#include <stdexcept>

CarteCampus::CarteCampus(
    const std::string& numero,
    const std::string& matricule
)
    : numero_(numero),
      matricule_(matricule),
      solde_(0),
      bloquee_(false)
{
}

void CarteCampus::recharger(int montant)
{
    if (montant <= 0)
        throw std::invalid_argument("montant invalide");

    if (bloquee_)
        return;

    solde_ += montant;

    historique_.push_back(
        {TypeOperation::Recharge,
         montant,
         "Recharge",
         solde_});
}

bool CarteCampus::payer(
    int montant,
    const std::string& libelle
)
{
    if (montant <= 0)
        throw std::invalid_argument("montant invalide");

    if (bloquee_)
        return false;

    if (solde_ < montant)
        return false;

    solde_ -= montant;

    historique_.push_back(
        {TypeOperation::Paiement,
         montant,
         libelle,
         solde_});

    return true;
}

void CarteCampus::bloquer()
{
    bloquee_ = true;
}

void CarteCampus::debloquer()
{
    bloquee_ = false;
}

std::string CarteCampus::numero() const
{
    return numero_;
}

std::string CarteCampus::matricule() const
{
    return matricule_;
}

int CarteCampus::solde() const
{
    return solde_;
}

bool CarteCampus::estBloquee() const
{
    return bloquee_;
}

const std::vector<Operation>& CarteCampus::historique() const
{
    return historique_;
}