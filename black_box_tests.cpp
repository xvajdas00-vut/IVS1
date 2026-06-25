//======= Copyright (c) 2025, FIT VUT Brno, All rights reserved. ============//
//
// Purpose:     Red-Black Tree - public interface tests
//
// $NoKeywords: $ivs_project_1 $black_box_tests.cpp
// $Author:     Samuel Vajda <xvajdas00@stud.fit.vutbr.cz>
// $Date:       $2025-02-19
//============================================================================//
/**
 * @file black_box_tests.cpp
 * @author Samuel Vajda
 * 
 * @brief Implementace testu binarniho stromu.
 */

#include <vector>

#include "gtest/gtest.h"

#include "red_black_tree.h"


// Testovanie metódy FindNode nad prázdnym stromom
// Hľadáme neexistujúce hodnoty v prázdnom strome – vždy musí vrátiť nullptr.
TEST(EmptyTree, FindNode) {
    BinaryTree tree;
    EXPECT_EQ(tree.FindNode(10), nullptr);
    EXPECT_EQ(tree.FindNode(-5), nullptr);
    EXPECT_EQ(tree.FindNode(0), nullptr);
}

// Testovanie metódy DeleteNode nad prázdnym stromom
// Pokúšame sa vymazať neexistujúce uzly – vždy musí vrátiť false.
TEST(EmptyTree, DeleteNode) {
    BinaryTree tree;
    EXPECT_FALSE(tree.DeleteNode(10));
    EXPECT_FALSE(tree.DeleteNode(-5));
    EXPECT_FALSE(tree.DeleteNode(0));
}

// Testovanie metódy InsertNode nad prázdnym stromom
TEST(EmptyTree, InsertNode) {
    BinaryTree tree;
    auto root = tree.InsertNode(10);

    EXPECT_TRUE(root.first);  // Kontrola, že uzol bol vložený
    EXPECT_NE(root.second, nullptr);  // Nemal by byť nullptr
    EXPECT_EQ(root.second->key, 10);  // Kľúč uzla by mal byť 10
    EXPECT_EQ(tree.GetRoot(), root.second);  // Kontrola, že vložený uzol je koreňom (mal by byť, keďže je prvý?)
}

// Testovanie metódy FindNode nad neprázdnym stromom
TEST(NonEmptyTree, FindNode) {
    BinaryTree tree;
    tree.InsertNode(10);
    tree.InsertNode(20);
    EXPECT_NE(tree.FindNode(10), nullptr); // Hľadanie existujúceho uzla
    EXPECT_EQ(tree.FindNode(30), nullptr); // Hľadanie neexistujúceho uzla
}

// Testovanie metódy DeleteNode nad neprázdnym stromom
TEST(NonEmptyTree, DeleteNode) {
    BinaryTree tree;
    tree.InsertNode(10);
    tree.InsertNode(20);
    EXPECT_TRUE(tree.DeleteNode(10));
    EXPECT_FALSE(tree.DeleteNode(30));  // Kontrola, že sa neexistujúci uzol neodstráni
}

// Testovanie metódy InsertNode nad neprázdnym stromom
TEST(NonEmptyTree, InsertNode) {
    BinaryTree tree;
    tree.InsertNode(10);
    auto node = tree.InsertNode(20);
    EXPECT_TRUE(node.first);
    EXPECT_NE(node.second, nullptr);
    EXPECT_EQ(node.second->key, 20);
    EXPECT_NE(tree.GetRoot(), node.second); // Novovložený uzol v neprázdnom strome nemôže byť koreňom
}

// Test na kontrolu 1. Axiomu (všetky listy sú čierne)
TEST(TreeAxioms, Axiom1) {
    BinaryTree tree;
    tree.InsertNode(10);
    tree.InsertNode(20);
    tree.InsertNode(50);

    // Vektor, ktorý bude obsahovať všetky listové uzly stromu
    std::vector<BinaryTree::Node_t*> leafs;
    tree.GetLeafNodes(leafs);

    for (auto node : leafs) {
        EXPECT_EQ(node->color, BinaryTree::BLACK); // Kontrola, že všetky listy sú čierne
    }
}

// Test na kontrolu 2. Axiomu (potomkovia červeného uzla sú čierne)
TEST(TreeAxioms, Axiom2) {
    BinaryTree tree;
    tree.InsertNode(10);
    tree.InsertNode(20);
    tree.InsertNode(50);

    // Vektor, ktorý bude obsahovať všetky uzly stromu
    std::vector<BinaryTree::Node_t*> allNodes;
    tree.GetAllNodes(allNodes);

    for (auto node : allNodes) {
        if (node->color == BinaryTree::RED) {
            EXPECT_EQ(node->pLeft->color, BinaryTree::BLACK); // Lavy potomok je čierny
            EXPECT_EQ(node->pRight->color, BinaryTree::BLACK); // Pravy potomok je čierny
        }
    }
}

// Test na kontrolu 3. Axiomu (cesta od každého listu obsahuje rovnaký počet čiernych uzlov)
TEST(TreeAxioms, Axiom3){
    BinaryTree tree;
    tree.InsertNode(10);
    tree.InsertNode(20);
    tree.InsertNode(50);

    std::vector<BinaryTree::Node_t*> leafs;
    tree.GetLeafNodes(leafs);

    int blackNodes = -1;

    // Prechádzame všetky listové uzly a zisťujeme počet čiernych uzlov na ceste k ich koreňu
    for(auto node : leafs){
        int count = 0;
        BinaryTree::Node_t* current = node;
        while(current != nullptr){
            if(current->color == BinaryTree::BLACK){
                count++;
            }
            current = current->pParent;
        }
        if(blackNodes == -1){
            blackNodes = count;
        }
        else{
            EXPECT_EQ(blackNodes, count); // Kontrola, že každá cesta má rovnaký počet čiernych uzlov
        }
    }
}

/*** Konec souboru black_box_tests.cpp ***/
