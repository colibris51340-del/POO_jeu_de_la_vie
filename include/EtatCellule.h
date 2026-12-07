#pragma once

class EtatCellule {
public:
    virtual bool getEtat() const = 0;

    virtual ~EtatCellule() = default;
};