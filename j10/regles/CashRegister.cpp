
#include "CashRegister.h"

// Constructeur : la caisse commence avec 0 FCFA
CashRegister::CashRegister() noexcept
    : m_balance(0)
{
}

// Consulter le solde
nkentseu::nk_uint32 CashRegister::getBalance() const noexcept
{
    return m_balance;
}

// Ajouter de l'argent dans la caisse
nkentseu::nk_bool CashRegister::deposit(
    nkentseu::nk_uint32 amount
) noexcept
{
    if (amount == 0)
    {
        return false;
    }

    constexpr nkentseu::nk_uint32 MAX_BALANCE =
        static_cast<nkentseu::nk_uint32>(-1);

    // Vérifier le dépassement de capacité
    if (amount > MAX_BALANCE - m_balance)
    {
        return false;
    }

    m_balance += amount;

    return true;
}

// Vérifier si un retrait est possible
nkentseu::nk_bool CashRegister::canWithdraw(
    nkentseu::nk_uint32 amount
) const noexcept
{
    return amount > 0 && amount <= m_balance;
}

// Retirer de l'argent
nkentseu::nk_bool CashRegister::withdraw(
    nkentseu::nk_uint32 amount
) noexcept
{
    if (!canWithdraw(amount))
    {
        return false;
    }

    m_balance -= amount;

    return true;
}
