#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../studentas.h"
#include "../funkcijos.h"
#include <sstream>

TEST_CASE("Studento galutinio balo skaiciavimas") {
    Studentas s("Jonas", "Jonaitis", {8, 10}, 6);
    CHECK(s.vardas() == "Jonas");
    CHECK(s.pavarde() == "Jonaitis");
    CHECK(s.galVid() == doctest::Approx(7.2));
    CHECK(s.galMed() == doctest::Approx(7.2));
}

TEST_CASE("Medianos skaiciavimas su nelyginiu pazymiu kiekiu") {
    Studentas s("Ona", "Onaityte", {10, 5, 6}, 8);
    CHECK(s.galVid() == doctest::Approx(7.6));
    CHECK(s.galMed() == doctest::Approx(7.2));
}

TEST_CASE("Rule of Three (kopijavimas ir priskyrimas)") {
    Studentas a("Petras", "Petraitis", {9, 10}, 9);
    
    Studentas b = a;
    CHECK(b.vardas() == "Petras");
    CHECK(b.galVid() == doctest::Approx(a.galVid()));

    Studentas c;
    c = a;
    CHECK(c.pavarde() == "Petraitis");
    CHECK(c.galVid() == doctest::Approx(a.galVid()));
}

TEST_CASE("Ivesties ir isvesties operatoriai") {
    std::istringstream iss("Antanas Antanaitis 8 9 10 7");
    Studentas s;
    iss >> s;

    CHECK(s.vardas() == "Antanas");
    CHECK(s.pavarde() == "Antanaitis");
    CHECK(s.pazymiai().size() == 3);
    CHECK(s.egzaminas() == 7);
    CHECK(s.galVid() == doctest::Approx(7.8));

    std::ostringstream oss;
    oss << s;
    CHECK(oss.str().find("Antanas") != std::string::npos);
    CHECK(oss.str().find("Antanaitis") != std::string::npos);
}

TEST_CASE("Vidurkio ir medianos pagalbines funkcijos") {
    std::vector<int> paz = {4, 8, 6, 10};
    CHECK(vidurkis(paz) == doctest::Approx(7.0));
    CHECK(mediana(paz) == doctest::Approx(7.0));
}
