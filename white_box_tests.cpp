//======= Copyright (c) 2025, FIT VUT Brno, All rights reserved. ============//
//
// Purpose:     White Box - test suite
//
// $NoKeywords: $ivs_project_1 $white_box_tests.cpp
// $Author:     Samuel Vajda <xvajdas00@stud.fit.vutbr.cz>
// $Date:       $2025-02-19
//============================================================================//
/**
 * @file white_box_tests.cpp
 * @author Samuel Vajda
 * 
 * @brief Implementace testu hasovaci tabulky.
 */

#include <vector>

#include "gtest/gtest.h"

#include "white_box_code.h"


// Testy pre konštruktor a deštruktor
// Tento test overuje, či konštruktor vytvorí prázdnu hashovaciu tabuľku
TEST(HashMapTest, ConstructorCreatesEmptyHashMap) {
    hash_map_t* map = hash_map_ctor();  // Vytvorenie hashovacej tabuľky
    ASSERT_NE(map, nullptr);  // Skontroluje, či tabuľka nebola NULL
    EXPECT_EQ(hash_map_size(map), 0);  // Skontroluje, že veľkosť tabuľky je 0
    hash_map_dtor(map);  // Uvoľní pamäť po testovaní
}

// Test deštruktora, ktorý zabezpečuje, že po zničení tabuľky sa správne uvoľní pamäť
TEST(HashMapTest, DestructorFreesMemory) {
    hash_map_t* map = hash_map_ctor();  // Vytvorenie tabuľky
    hash_map_dtor(map);  // Uvoľnenie tabuľky
    // Nemáme priame overenie, ale aspoň test nespadne.
}

// Testy pre operácie hash_map_put a hash_map_get
// Tento test overuje vkladanie a získavanie hodnôt do hashovacej tabuľky
TEST(HashMapTest, InsertAndRetrieveValue) {
    hash_map_t* map = hash_map_ctor();  // Vytvorenie tabuľky
    ASSERT_NE(map, nullptr);  // Kontrola, že tabuľka nebola NULL
    
    EXPECT_EQ(hash_map_put(map, "key1", 50), OK);  // Vkladanie kľúča a hodnoty
    int value;
    EXPECT_EQ(hash_map_get(map, "key1", &value), OK);  // Získavanie hodnoty podľa kľúča
    EXPECT_EQ(value, 50);  // Skontrolovanie, že získaná hodnota je správna
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

// Test overujúci, že pri opätovnom vložení rovnakého kľúča sa hodnota prepíše
TEST(HashMapTest, InsertDuplicateKeyOverwritesValue) {
    hash_map_t* map = hash_map_ctor();
    ASSERT_NE(map, nullptr);
    
    EXPECT_EQ(hash_map_put(map, "key1", 50), OK);  // Vkladanie kľúča
    EXPECT_EQ(hash_map_put(map, "key1", 100), KEY_ALREADY_EXISTS);  // Pokus o opätovné vloženie rovnakého kľúča
    
    int value;
    EXPECT_EQ(hash_map_get(map, "key1", &value), OK);  // Získanie hodnoty pre kľúč
    EXPECT_EQ(value, 100);  // Skontrolovanie, že hodnota bola prepísaná
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

// Test na získanie hodnoty pre neexistujúci kľúč
TEST(HashMapTest, GetNonExistentKeyReturnsError) {
    hash_map_t* map = hash_map_ctor();
    ASSERT_NE(map, nullptr);
    
    int value;
    EXPECT_EQ(hash_map_get(map, "nonexistent", &value), KEY_ERROR);  // Skontroluje, že chybový kód je vrátený
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

// Test na odstránenie existujúceho kľúča
TEST(HashMapTest, RemoveExistingKey) {
    hash_map_t* map = hash_map_ctor();
    ASSERT_NE(map, nullptr);
    
    EXPECT_EQ(hash_map_put(map, "key1", 50), OK);  // Vkladanie kľúča
    EXPECT_EQ(hash_map_remove(map, "key1"), OK);  // Odstránenie kľúča
    EXPECT_EQ(hash_map_contains(map, "key1"), false);  // Skontrolovanie, že kľúč už neexistuje
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

// Test na pokus o odstránenie neexistujúceho kľúča
TEST(HashMapTest, RemoveNonExistentKeyReturnsError) {
    hash_map_t* map = hash_map_ctor();
    ASSERT_NE(map, nullptr);
    
    EXPECT_EQ(hash_map_remove(map, "key1"), KEY_ERROR);  // Skontroluje, že chybový kód je vrátený
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

// Test na správne aktualizovanie veľkosti tabuľky pri operáciách
TEST(HashMapTest, SizeUpdatesCorrectly) {
    hash_map_t* map = hash_map_ctor();
    ASSERT_NE(map, nullptr);
    
    EXPECT_EQ(hash_map_size(map), 0);  // Po vytvorení je tabuľka prázdna
    EXPECT_EQ(hash_map_put(map, "key1", 50), OK);  // Vkladanie kľúča
    EXPECT_EQ(hash_map_size(map), 1);  // Veľkosť by mala byť 1 po vkladaní
    EXPECT_EQ(hash_map_remove(map, "key1"), OK);  // Odstránenie kľúča
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

// Test na zmenu kapacity tabuľky pri rezervácii
TEST(HashMapTest, CapacityIncreasesWithReserve) {
    hash_map_t* map = hash_map_ctor();
    ASSERT_NE(map, nullptr);
    
    size_t initial_capacity = hash_map_capacity(map);  // Počiatočná kapacita
    EXPECT_EQ(hash_map_reserve(map, initial_capacity * 2), OK);  // Rezervovanie novej kapacity
    EXPECT_GE(hash_map_capacity(map), initial_capacity * 2);  // Skontrolovanie, že kapacita sa zvýšila
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

// Test na spracovanie kolízií hashovacích hodnôt
TEST(HashMapTest, HandleHashCollisions) {
    hash_map_t* map = hash_map_ctor();
    ASSERT_NE(map, nullptr);
    
    EXPECT_EQ(hash_map_put(map, "key1", 50), OK);  // Vkladanie kľúča
    EXPECT_EQ(hash_map_put(map, "key2", 84), OK);  // Vkladanie ďalšieho kľúča (možná kolízia)
    
    int value1, value2;
    EXPECT_EQ(hash_map_get(map, "key1", &value1), OK);  // Získanie prvej hodnoty
    EXPECT_EQ(hash_map_get(map, "key2", &value2), OK);  // Získanie druhej hodnoty
    EXPECT_EQ(value1, 50);  // Overenie prvej hodnoty
    EXPECT_EQ(value2, 84);  // Overenie druhej hodnoty
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

// Test na vymazanie všetkých položiek z tabuľky
TEST(HashMapTest, ClearRemovesAllEntries) {
    hash_map_t* map = hash_map_ctor();
    ASSERT_NE(map, nullptr);
    
    EXPECT_EQ(hash_map_put(map, "key1", 50), OK);  // Vkladanie kľúča
    EXPECT_EQ(hash_map_put(map, "key2", 84), OK);  // Vkladanie ďalšieho kľúča
    
    hash_map_clear(map);  // Vymazanie všetkých položiek
    EXPECT_EQ(hash_map_size(map), 0);  // Skontrolovanie, že tabuľka je prázdna
    EXPECT_EQ(hash_map_contains(map, "key1"), false);  // Skontrolovanie, že kľúč "key1" už neexistuje
    EXPECT_EQ(hash_map_contains(map, "key2"), false);  // Skontrolovanie, že kľúč "key2" už neexistuje
    
    hash_map_dtor(map);  // Uvoľnenie tabuľky
}

/*** Konec souboru white_box_tests.cpp ***/
