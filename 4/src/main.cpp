#include "../include/star.h"
#include "../include/planet.h"
#include "../include/moon.h"
#include "../include/body_collection.h"

#include <iostream>

int main() {
    Star star(1.989e30, 6.96e8, 5778);
    Planet planet(5.972e24, 6.371e6, 288);
    Moon moon(7.342e22, 1.737e6, 2.36e6, 2.36e6);

    BodyCollection bodies;

    bodies.add(star);
    bodies.add(planet);
    bodies.add(moon);

    std::cout << "Celestial bodies:\n";

    for (std::size_t i = 0; i < bodies.size(); ++i) {
        std::cout << bodies[i] << '\n';

        std::cout << "Metric: " << static_cast<double>(bodies[i]) << '\n';

        // Star
        if (auto* s = dynamic_cast<Star*>(&bodies[i]))
            std::cout << "Stellar class: " << s->stellarClass() << '\n';

        // Planet
        if (auto* p = dynamic_cast<Planet*>(&bodies[i]))
            std::cout << "Habitable: " << std::boolalpha << p->isHabitable() << '\n';

        // Moon
        if (auto* m = dynamic_cast<Moon*>(&bodies[i])) {
            std::cout << "Tidally locked: "
                      << std::boolalpha
                      << m->tidallyLocked() << '\n';
        }

        std::cout << '\n';
    }

    std::cout << "Total metric: "
              << bodies.totalMetric() << '\n';

    Planet planet2(5.972e24, 6.371e6, 300);

    std::cout << "Equal by metric: "
              << std::boolalpha
              << (planet == planet2) << '\n';

    // Копирование коллекции
    BodyCollection copy = bodies;

    // Удаление из копии не влияет на оригинал
    copy.remove(0);

    std::cout << "Original size: " << bodies.size() << '\n';
    std::cout << "Copy size: " << copy.size() << '\n';

    std::cout << "Byeeeeee! https://c.tenor.com/qUzNsfGBKBwAAAAd/tenor.gif\n";


    return 0;
}