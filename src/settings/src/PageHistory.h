#pragma once

// Atrás y Adelante entre las páginas (AppState.page) durante la sesión. Solo es la lógica:
// AppController llama a visit() cuando cambia la página y se mueve con back() y forward().
// Vive en memoria; no se guarda en disco.

#include <cstddef>
#include <deque>
#include <optional>
#include <string>

struct PageHistoryEntry
{
    int page = 0;
    int subTab = 0;
    std::string search;
};

class PageHistory
{
public:
    // Páginas que se pueden recorrer hacia atrás (y hacia adelante). Las más antiguas se descartan.
    static constexpr std::size_t kLimit = 50;

    explicit PageHistory(int start = 0) : current_{ start, 0, {} } {}

    int current() const { return current_.page; }
    const PageHistoryEntry &currentEntry() const { return current_; }
    bool canBack() const { return !back_.empty(); }
    bool canForward() const { return !forward_.empty(); }

    void updateCurrentSubstate(int subTab, std::string search = {})
    {
        current_.subTab = subTab;
        current_.search = std::move(search);
    }

    // La página ahora es `page`. Si ya es la actual, no cambia nada; si es otra, la actual pasa
    // a la pila de atrás y la rama de adelante se borra.
    void visit(int page)
    {
        if (page == current_.page)
            return;
        push(back_, current_);
        forward_.clear();
        current_ = PageHistoryEntry{ page, 0, {} };
    }

    // La entrada a mostrar al retroceder, o nada si no hay historial.
    std::optional<PageHistoryEntry> backEntry()
    {
        if (back_.empty())
            return std::nullopt;
        push(forward_, current_);
        current_ = back_.back();
        back_.pop_back();
        return current_;
    }

    // La entrada a mostrar al avanzar, o nada si no hay adelante.
    std::optional<PageHistoryEntry> forwardEntry()
    {
        if (forward_.empty())
            return std::nullopt;
        push(back_, current_);
        current_ = forward_.back();
        forward_.pop_back();
        return current_;
    }

    std::optional<int> back()
    {
        auto e = backEntry();
        return e ? std::optional<int>(e->page) : std::nullopt;
    }

    std::optional<int> forward()
    {
        auto e = forwardEntry();
        return e ? std::optional<int>(e->page) : std::nullopt;
    }

private:
    static void push(std::deque<PageHistoryEntry> &stack, const PageHistoryEntry &entry)
    {
        stack.push_back(entry);
        if (stack.size() > kLimit)
            stack.pop_front();
    }

    PageHistoryEntry current_;
    std::deque<PageHistoryEntry> back_;    // la más antigua al frente; la última es la página anterior
    std::deque<PageHistoryEntry> forward_; // la última es la siguiente página al avanzar
};
