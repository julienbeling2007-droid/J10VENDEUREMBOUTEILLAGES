
#ifndef CASH_REGISTER_H
#define CASH_REGISTER_H

#include "NKCore/NkTypes.h"

class CashRegister
{
public:

    // Constructeur
    CashRegister() noexcept;

    // Consulter le solde
    nkentseu::nk_uint32 getBalance() const noexcept;

    // Ajouter de l'argent
    nkentseu::nk_bool deposit(
        nkentseu::nk_uint32 amount
    ) noexcept;

    // Vérifier si un montant est disponible
    nkentseu::nk_bool canWithdraw(
        nkentseu::nk_uint32 amount
    ) const noexcept;

    // Retirer de l'argent
    nkentseu::nk_bool withdraw(
        nkentseu::nk_uint32 amount
    ) noexcept;

private:

    // Solde de la caisse en FCFA
    nkentseu::nk_uint32 m_balance;
};

#endif
