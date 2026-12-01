#ifndef PESCA_CALIBRAVEL_HPP
#define PESCA_CALIBRAVEL_HPP

namespace pesca {

// Interface pura: apenas funcoes puramente virtuais e destrutor virtual, sem dados (R6)
class Calibravel {
public:
    virtual ~Calibravel() = default;

    virtual void calibrar_freio(double carga_kg) = 0;
    [[nodiscard]] virtual double carga_freio_kg() const = 0;
    [[nodiscard]] virtual bool calibrado() const = 0;
};

} // namespace pesca

#endif // PESCA_CALIBRAVEL_HPP