#include <gtest/gtest.h>

#include "../include/celestial_body.h"
#include "../include/star.h"
#include "../include/planet.h"
#include "../include/moon.h"
#include "../include/body_collection.h"

#include <sstream>
#include <string>
#include <cmath>
#include <memory>
#include <utility>
#include <stdexcept>

TEST(StarTest, Metric) {
    Star star(1.989e30, 6.96e8, 5778);

    double expected = CelestialBody::G * 1.989e30
                    / (6.96e8 * 6.96e8);

    EXPECT_NEAR(star.metric(), expected, 1e-9);
}

TEST(PlanetTest, Metric) {
    Planet planet(5.972e24, 6.371e6, 288);

    double expected = CelestialBody::G * 5.972e24
                    / (6.371e6 * 6.371e6);

    EXPECT_NEAR(planet.metric(), expected, 1e-9);
}

TEST(MoonTest, Metric) {
    Moon moon(7.342e22, 1.737e6, 2.36e6, 2.36e6);

    double expected = CelestialBody::G * 7.342e22
                    / (1.737e6 * 1.737e6);

    EXPECT_NEAR(moon.metric(), expected, 1e-9);
}

TEST(StarTest, StellarClass) {
    Star star(1e30, 1e8, 5778);

    EXPECT_EQ(star.stellarClass(), 'G');
}

TEST(PlanetTest, Habitable) {
    // g = 9.8 m/s^2, T = 290 K
    Planet planet(
        9.8 / CelestialBody::G,
        1.0,
        290.0
    );

    EXPECT_TRUE(planet.isHabitable());
}

TEST(PlanetTest, NotHabitableByTemperature) {
    Planet planet(
        9.8 / CelestialBody::G,
        1.0,
        400.0
    );

    EXPECT_FALSE(planet.isHabitable());
}

TEST(MoonTest, TidallyLocked) {
    Moon moon(1e22, 1e6, 1000.0, 1000.0);

    EXPECT_TRUE(moon.tidallyLocked());
}

TEST(MoonTest, NotTidallyLocked) {
    Moon moon(1e22, 1e6, 1000.0, 2000.0);

    EXPECT_FALSE(moon.tidallyLocked());
}

TEST(DynamicCastTest, CorrectType) {
    Star star(1e30, 1e8, 5000);

    CelestialBody* body = &star;

    EXPECT_NE(dynamic_cast<Star*>(body), nullptr);
}

TEST(DynamicCastTest, WrongType) {
    Star star(1e30, 1e8, 5000);

    CelestialBody* body = &star;

    EXPECT_EQ(dynamic_cast<Moon*>(body), nullptr);
}

TEST(DynamicCastTest, PlanetCorrectType) {
    Planet planet(1e24, 1e6, 290);

    CelestialBody* body = &planet;

    EXPECT_NE(dynamic_cast<Planet*>(body), nullptr);
}

TEST(CollectionTest, EmptyCollection) {
    BodyCollection collection;

    EXPECT_EQ(collection.size(), 0);
    EXPECT_DOUBLE_EQ(collection.totalMetric(), 0.0);
}

TEST(CollectionTest, AddAndRemove) {
    BodyCollection collection;

    Star star(1e30, 1e8, 5000);

    collection.add(star);

    EXPECT_EQ(collection.size(), 1);

    collection.remove(0);

    EXPECT_EQ(collection.size(), 0);
}

TEST(CollectionTest, TotalMetric) {
    BodyCollection collection;

    Star star(1e30, 1e8, 5000);
    Planet planet(1e24, 1e6, 290);
    Moon moon(1e22, 1e5, 1000, 1000);

    collection.add(star);
    collection.add(planet);
    collection.add(moon);

    double expected = star.metric()
                    + planet.metric()
                    + moon.metric();

    EXPECT_NEAR(collection.totalMetric(), expected, 1e-9);
}

TEST(CollectionTest, CopyIsIndependent) {
    BodyCollection original;

    Star star(1e30, 1e8, 5000);
    Planet planet(1e24, 1e6, 290);

    original.add(star);
    original.add(planet);

    BodyCollection copy(original);

    copy.remove(0);

    EXPECT_EQ(original.size(), 2);
    EXPECT_EQ(copy.size(), 1);
}

TEST(CollectionTest, MoveConstructor) {
    BodyCollection original;

    Star star(1e30, 1e8, 5000);
    original.add(star);

    BodyCollection moved(std::move(original));

    EXPECT_EQ(moved.size(), 1);
    EXPECT_EQ(original.size(), 0);
}

TEST(CollectionTest, CopyAssignment) {
    BodyCollection a;
    BodyCollection b;

    Star star(1e30, 1e8, 5000);
    Planet planet(1e24, 1e6, 290);

    a.add(star);
    a.add(planet);

    b = a;

    EXPECT_EQ(b.size(), 2);

    b.remove(0);

    EXPECT_EQ(a.size(), 2);
    EXPECT_EQ(b.size(), 1);
}

TEST(CollectionTest, MoveAssignment) {
    BodyCollection a;
    BodyCollection b;

    Star star(1e30, 1e8, 5000);

    a.add(star);

    b = std::move(a);

    EXPECT_EQ(b.size(), 1);
    EXPECT_EQ(a.size(), 0);
}

TEST(StreamTest, StarOutput) {
    Star star(1e30, 1e8, 5000);

    std::ostringstream out;
    out << star;

    EXPECT_NE(out.str().find("Star:"), std::string::npos);
    EXPECT_NE(out.str().find("M="), std::string::npos);
    EXPECT_NE(out.str().find("R="), std::string::npos);
    EXPECT_NE(out.str().find("T="), std::string::npos);
}

TEST(StreamTest, PlanetInput) {
    Planet planet;

    std::istringstream in("5.972e24 6.371e6 288");

    in >> planet;

    EXPECT_TRUE(in);

    double expected = CelestialBody::G * 5.972e24
                    / (6.371e6 * 6.371e6);

    EXPECT_NEAR(planet.metric(), expected, 1e-9);
}

TEST(StreamTest, MoonInput) {
    Moon moon;

    std::istringstream in("7.342e22 1.737e6 1000 1000");

    in >> moon;

    EXPECT_TRUE(in);
    EXPECT_TRUE(moon.tidallyLocked());
}

TEST(OperatorTest, DoubleConversion) {
    Planet planet(1e24, 1e6, 290);

    double value = static_cast<double>(planet);

    EXPECT_DOUBLE_EQ(value, planet.metric());
}

TEST(OperatorTest, EqualByMetric) {
    Planet a(1e24, 1e6, 290);
    Planet b(2e24, std::sqrt(2.0) * 1e6, 300);

    EXPECT_TRUE(a == b);
}

TEST(OperatorTest, NotEqualByMetric) {
    Planet a(1e24, 1e6, 290);
    Planet b(2e24, 1e6, 300);

    EXPECT_FALSE(a == b);
}
TEST(ValidationTest, ZeroRadius) {
    EXPECT_THROW(
        Star(1e30, 0, 5000),
        std::invalid_argument
    );
}

TEST(ValidationTest, NegativeMass) {
    EXPECT_THROW(
        Planet(-1e24, 1e6, 290),
        std::invalid_argument
    );
}

TEST(ValidationTest, InvalidMoonPeriod) {
    EXPECT_THROW(
        Moon(1e22, 1e6, 0, 1000),
        std::invalid_argument
    );
}

TEST(ValidationTest, InvalidInput) {
    Planet planet;

    std::istringstream in("-1 1000 290");

    in >> planet;

    EXPECT_FALSE(in);
}

namespace {

int destructionCount = 0;

class TrackingBody : public CelestialBody {
public:
    ~TrackingBody() override {
        ++destructionCount;
    }

    double metric() const override {
        return 1.0;
    }

    void print(std::ostream& out) const override {
        out << "TrackingBody";
    }

    void read(std::istream&) override {}

    CelestialBody* clone() const override {
        return new TrackingBody(*this);
    }
};

}

TEST(MemoryTest, DerivedDestructorCalled) {
    destructionCount = 0;

    {
        CelestialBody* body = new TrackingBody();

        delete body;
    }

    EXPECT_EQ(destructionCount, 1);
}

TEST(MemoryTest, CollectionDeletesObjects) {
    destructionCount = 0;

    {
        TrackingBody body;

        {
            BodyCollection collection;
            collection.add(body);
        }

        // Удалён объект, созданный коллекцией
        EXPECT_EQ(destructionCount, 1);
    }

    // Удалён исходный объект
    EXPECT_EQ(destructionCount, 2);
}