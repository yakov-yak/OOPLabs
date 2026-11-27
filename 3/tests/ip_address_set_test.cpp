#include <gtest/gtest.h>

#include "../include/ip_address.h"
#include "../include/ip_address_set.h"

#include <sstream>
#include <utility>

TEST(IPAddressSetTest, EmptySet) {
    IPAddressSet set;

    EXPECT_EQ(set.size(), 0);
    EXPECT_TRUE(set.empty());

    EXPECT_FALSE(set.contains(IPAddress(192, 168, 1, 1)));
    EXPECT_FALSE(set(IPAddress(192, 168, 1, 1)));
}

TEST(IPAddressSetTest, AddNewAndDuplicate) {
    IPAddressSet set;

    IPAddress ip(192, 168, 1, 1);

    EXPECT_TRUE(set.add(ip));
    EXPECT_FALSE(set.add(ip));

    EXPECT_EQ(set.size(), 1);
    EXPECT_TRUE(set.contains(ip));
}

TEST(IPAddressSetTest, RemoveExistingAndMissing) {
    IPAddressSet set;

    IPAddress ip1(192, 168, 1, 1);
    IPAddress ip2(10, 0, 0, 1);

    set.add(ip1);

    EXPECT_TRUE(set.remove(ip1));
    EXPECT_FALSE(set.remove(ip1));
    EXPECT_FALSE(set.remove(ip2));

    EXPECT_EQ(set.size(), 0);
    EXPECT_TRUE(set.empty());
}
TEST(IPAddressSetTest, ContainsAndCallOperator) {
    IPAddressSet set;

    IPAddress ip1(10, 0, 0, 1);
    IPAddress ip2(10, 0, 0, 2);

    set.add(ip1);

    EXPECT_TRUE(set.contains(ip1));
    EXPECT_TRUE(set(ip1));

    EXPECT_FALSE(set.contains(ip2));
    EXPECT_FALSE(set(ip2));
}

TEST(IPAddressSetTest, CopyIsIndependent) {
    IPAddressSet original;

    IPAddress ip1(10, 0, 0, 1);
    IPAddress ip2(10, 0, 0, 2);

    original.add(ip1);

    IPAddressSet copy(original);

    EXPECT_EQ(copy, original);

    copy.add(ip2);

    EXPECT_TRUE(copy.contains(ip2));
    EXPECT_FALSE(original.contains(ip2));

    EXPECT_EQ(original.size(), 1);
    EXPECT_EQ(copy.size(), 2);
}

TEST(IPAddressSetTest, MoveConstructor) {
    IPAddressSet source;

    source.add(IPAddress(10, 0, 0, 1));
    source.add(IPAddress(192, 168, 1, 1));

    IPAddressSet destination(std::move(source));

    EXPECT_EQ(destination.size(), 2);

    EXPECT_TRUE(destination.contains(
        IPAddress(10, 0, 0, 1)
    ));

    EXPECT_TRUE(destination.contains(
        IPAddress(192, 168, 1, 1)
    ));

    EXPECT_EQ(source.size(), 0);
    EXPECT_TRUE(source.empty());
}

TEST(IPAddressSetTest, SetOperations) {
    IPAddressSet A;
    IPAddressSet B;

    IPAddress ip1(10, 0, 0, 1);
    IPAddress ip2(10, 0, 0, 2);
    IPAddress ip3(10, 0, 0, 3);

    A.add(ip1);
    A.add(ip2);

    B.add(ip2);
    B.add(ip3);

    // Объединение
    IPAddressSet U = A | B;

    EXPECT_EQ(U.size(), 3);
    EXPECT_TRUE(U.contains(ip1));
    EXPECT_TRUE(U.contains(ip2));
    EXPECT_TRUE(U.contains(ip3));

    // Пересечение
    IPAddressSet I = A & B;

    EXPECT_EQ(I.size(), 1);
    EXPECT_TRUE(I.contains(ip2));

    EXPECT_FALSE(I.contains(ip1));
    EXPECT_FALSE(I.contains(ip3));

    // Разность A - B
    IPAddressSet D = A - B;

    EXPECT_EQ(D.size(), 1);
    EXPECT_TRUE(D.contains(ip1));

    EXPECT_FALSE(D.contains(ip2));
    EXPECT_FALSE(D.contains(ip3));

    // Операции не должны изменять исходные множества
    EXPECT_EQ(A.size(), 2);
    EXPECT_EQ(B.size(), 2);
}


TEST(IPAddressSetTest, EqualityAndInequality) {
    IPAddressSet A;
    IPAddressSet B;
    IPAddressSet C;

    IPAddress ip1(10, 0, 0, 1);
    IPAddress ip2(10, 0, 0, 2);

    A.add(ip1);
    A.add(ip2);

    B.add(ip2);
    B.add(ip1);

    C.add(ip1);

    EXPECT_TRUE(A == B);
    EXPECT_FALSE(A != B);

    EXPECT_FALSE(A == C);
    EXPECT_TRUE(A != C);
}


TEST(IPAddressSetTest, OutputFormat) {
    IPAddressSet set;

    set.add(IPAddress(192, 168, 1, 1));
    set.add(IPAddress(10, 0, 0, 1));

    std::ostringstream output;
    output << set;

    EXPECT_EQ(
        output.str(),
        "{ 10.0.0.1, 192.168.1.1 }"
    );
}


TEST(IPAddressSetTest, StressTest1000Elements) {
    IPAddressSet set;

    for (int i = 0; i < 1000; ++i) {
        IPAddress ip(
            10,
            i / 256,
            i % 256,
            1
        );

        EXPECT_TRUE(set.add(ip));
    }

    EXPECT_EQ(set.size(), 1000);

    // Проверяем отсутствие дубликатов
    for (int i = 0; i < 1000; ++i) {
        IPAddress ip(
            10,
            i / 256,
            i % 256,
            1
        );

        EXPECT_TRUE(set.contains(ip));

        // Повторное добавление должно быть отклонено
        EXPECT_FALSE(set.add(ip));
    }

    EXPECT_EQ(set.size(), 1000);
}

TEST(IPAddressSetTest, CopyAssignment) {
    IPAddressSet A;
    IPAddressSet B;

    A.add(IPAddress(10, 0, 0, 1));
    A.add(IPAddress(10, 0, 0, 2));

    B.add(IPAddress(192, 168, 1, 1));

    B = A;

    EXPECT_EQ(A, B);

    B.add(IPAddress(10, 0, 0, 3));

    EXPECT_EQ(A.size(), 2);
    EXPECT_EQ(B.size(), 3);
}

TEST(IPAddressSetTest, MoveAssignment) {
    IPAddressSet A;
    IPAddressSet B;

    A.add(IPAddress(10, 0, 0, 1));
    A.add(IPAddress(10, 0, 0, 2));

    B.add(IPAddress(192, 168, 1, 1));

    B = std::move(A);

    EXPECT_EQ(B.size(), 2);

    EXPECT_TRUE(B.contains(IPAddress(10, 0, 0, 1)));
    EXPECT_TRUE(B.contains(IPAddress(10, 0, 0, 2)));

    EXPECT_EQ(A.size(), 0);
    EXPECT_TRUE(A.empty());
}

TEST(IPAddressSetTest, SortedOrder) {
    IPAddressSet set;

    set.add(IPAddress(192, 168, 1, 1));
    set.add(IPAddress(10, 0, 0, 1));
    set.add(IPAddress(172, 16, 0, 1));

    EXPECT_TRUE(
        set[0] == IPAddress(10, 0, 0, 1)
    );

    EXPECT_TRUE(
        set[1] == IPAddress(172, 16, 0, 1)
    );

    EXPECT_TRUE(
        set[2] == IPAddress(192, 168, 1, 1)
    );
}

TEST(IPAddressSetTest, ChainOperators) {
    IPAddressSet set;

    set += IPAddress(10, 0, 0, 1);
    set += IPAddress(10, 0, 0, 2);
    set -= IPAddress(10, 0, 0, 1);

    EXPECT_EQ(set.size(), 1);
    EXPECT_TRUE(set.contains(IPAddress(10, 0, 0, 2)));
}