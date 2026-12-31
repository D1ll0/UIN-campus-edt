#ifndef TABLEAU_NOTES_HPP
#define TABLEAU_NOTES_HPP

#include <cstddef>
#include <type_traits>
#include <utility>

class TableauNotes {
public:
    explicit TableauNotes(std::size_t n)
        : donnees_{n ? new double[n]{} : nullptr}, taille_{n}
    {
    }

    // Constructeur de copie profonde
    TableauNotes(const TableauNotes& autre)
        : donnees_{autre.taille_ ? new double[autre.taille_] : nullptr},
          taille_{autre.taille_}
    {
        for (std::size_t i = 0; i < taille_; ++i)
            donnees_[i] = autre.donnees_[i];
    }

    // Constructeur de déplacement
    TableauNotes(TableauNotes&& autre) noexcept
        : donnees_{std::exchange(autre.donnees_, nullptr)},
          taille_{std::exchange(autre.taille_, 0)}
    {
    }

    ~TableauNotes()
    {
        delete[] donnees_;
    }

    // Copie-et-échange : un seul opérateur d'affectation
    TableauNotes& operator=(TableauNotes autre) noexcept
    {
        swap(*this, autre);
        return *this;
    }

    friend void swap(TableauNotes& a, TableauNotes& b) noexcept
    {
        using std::swap;
        swap(a.donnees_, b.donnees_);
        swap(a.taille_, b.taille_);
    }

    double& operator[](std::size_t i)
    {
        return donnees_[i];
    }

    const double& operator[](std::size_t i) const
    {
        return donnees_[i];
    }

    std::size_t taille() const noexcept
    {
        return taille_;
    }

private:
    double* donnees_;
    std::size_t taille_;
};

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);

#endif
