// Plik: RandomTraitGenerator.hpp

#ifndef P1_CPP_LAB_RANDOMTRAITGENERATOR_HPP
#define P1_CPP_LAB_RANDOMTRAITGENERATOR_HPP

#include <string>
#include <array>
#include <random>

// --- Generator dla Inżyniera (nazwa wydziału) ---
inline constexpr std::array faculties = {
    "Elektroniki i Technik Informacyjnych",
    "Mechaniczny Energetyki i Lotnictwa",
    "Inżynierii Lądowej",
    "Zarządzania",
    "Fizyki",
    "Matematyki i Nauk Informacyjnych"
};

inline auto getRandomFaculty() -> std::string {
    // Używamy 'static', aby generator był inicjowany tylko raz.
    static auto prng = std::mt19937{std::random_device{}()};
    auto distribution = std::uniform_int_distribution<std::size_t>{0, faculties.size() - 1};
    return std::string(faculties[distribution(prng)]);
}


// --- Generator dla Magazyniera (wózek widłowy) ---
inline auto getRandomForkliftLicense() -> bool {
    static auto prng = std::mt19937{std::random_device{}()};
    // Dystrybucja 0 lub 1 (50% szans)
    auto distribution = std::uniform_int_distribution<int>{0, 1};
    return distribution(prng) == 1; // Zwróci 'true' jeśli wylosowano 1, wpp. 'false'
}


// --- Generator dla Marketera (liczba followersów) ---
inline auto getRandomFollowers() -> int {
    static auto prng = std::mt19937{std::random_device{}()};
    // Losowa liczba obserwujących, np. między 500 a 150 000
    auto distribution = std::uniform_int_distribution<int>{500, 150000};
    return distribution(prng);
}


// --- Generator dla Robotnika (rozmiar buta) ---
inline auto getRandomShoeSize() -> double {
    static auto prng = std::mt19937{std::random_device{}()};
    // Losowy rozmiar buta, np. między 38.0 a 47.0
    // Używamy uniform_real_distribution dla liczb zmiennoprzecinkowych
    auto distribution = std::uniform_real_distribution<double>{38.0, 47.0};
    // Dla realizmu, zaokrąglimy do połówki rozmiaru
    double size = distribution(prng);
    return std::round(size * 2.0) / 2.0;
}

#endif //P1_CPP_LAB_RANDOMTRAITGENERATOR_HPP