#include <catch2/catch_test_macros.hpp>
#include "saludo/saludo.h"

TEST_CASE("El saludo inicial es hola mundo", "[saludo]") {
    REQUIRE(saludo() == "Hola, mundo");
}
