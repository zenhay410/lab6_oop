#include <gtest/gtest.h>
#include "Game/DungeonEditor.h"

TEST(DungeonEditorTest, AddNPCBasic) {
    DungeonEditor editor;

    EXPECT_TRUE(editor.addNPC("Knight",   "K1", 0,   0));
    EXPECT_TRUE(editor.addNPC("Squirrel", "S1", 10, 10));
    EXPECT_TRUE(editor.addNPC("Pegasus",  "P1", 300, 300));

    EXPECT_EQ(editor.getNPCCount(), 3u);
}

TEST(DungeonEditorTest, InvalidCoordinates) {
    DungeonEditor editor;

    EXPECT_FALSE(editor.addNPC("Knight",   "Bad1", -10, 10));
    EXPECT_FALSE(editor.addNPC("Squirrel", "Bad2",  10, 600));
    EXPECT_FALSE(editor.addNPC("Pegasus",  "Bad3",  10, 1200));

    EXPECT_EQ(editor.getNPCCount(), 0u);
}

TEST(DungeonEditorTest, UniqueNames) {
    DungeonEditor editor;

    EXPECT_TRUE(editor.addNPC("Knight", "Hero", 0, 0));
    EXPECT_FALSE(editor.addNPC("Squirrel", "Hero", 10, 10));

    EXPECT_EQ(editor.getNPCCount(), 1u);
}

TEST(DungeonEditorTest, BattleLogicBasic) {
    DungeonEditor editor;

    EXPECT_TRUE(editor.addNPC("Knight",   "K1", 0, 0));
    EXPECT_TRUE(editor.addNPC("Squirrel", "S1", 1, 0));
    EXPECT_TRUE(editor.addNPC("Pegasus",  "P1", 1000, 1000));

    EXPECT_EQ(editor.getNPCCount(), 3u);

    editor.startBattle(10.0);

    EXPECT_GE(editor.getNPCCount(), 1u);
    EXPECT_LE(editor.getNPCCount(), 2u);
}

TEST(DungeonEditorTest, BattleMultiplePairs) {
    DungeonEditor editor;

    for (int i = 0; i < 10; ++i) {
        std::string kname = "K" + std::to_string(i);
        std::string sname = "S" + std::to_string(i);
        EXPECT_TRUE(editor.addNPC("Knight",   kname, i * 5,     0));
        EXPECT_TRUE(editor.addNPC("Squirrel", sname, i * 5 + 1, 0));
    }

    EXPECT_EQ(editor.getNPCCount(), 20u);

    editor.startBattle(10.0);

    EXPECT_GE(editor.getNPCCount(), 10u);
    EXPECT_LE(editor.getNPCCount(), 20u);
}

TEST(DungeonEditorTest, BattleRangeEffect) {
    DungeonEditor editor;

    EXPECT_TRUE(editor.addNPC("Knight",   "K1", 0,   0));
    EXPECT_TRUE(editor.addNPC("Squirrel", "S1", 50,  0));
    EXPECT_TRUE(editor.addNPC("Squirrel", "S2", 100, 0));

    size_t before = editor.getNPCCount();
    EXPECT_EQ(before, 3u);

    editor.startBattle(10.0);
    size_t afterSmall = editor.getNPCCount();
    EXPECT_EQ(afterSmall, before);

    editor.startBattle(100.0);
    size_t afterBig = editor.getNPCCount();
    EXPECT_GE(afterBig, 1u);
    EXPECT_LE(afterBig, 3u);
}

TEST(DungeonEditorTest, MixedTypesCluster) {
    DungeonEditor editor;

    EXPECT_TRUE(editor.addNPC("Knight",   "K1", 0, 0));
    EXPECT_TRUE(editor.addNPC("Squirrel", "S1", 1, 0));
    EXPECT_TRUE(editor.addNPC("Pegasus",  "P1", 2, 0));

    EXPECT_TRUE(editor.addNPC("Knight",   "K2", 10, 0));
    EXPECT_TRUE(editor.addNPC("Squirrel", "S2", 11, 0));
    EXPECT_TRUE(editor.addNPC("Pegasus",  "P2", 12, 0));

    EXPECT_EQ(editor.getNPCCount(), 6u);

    editor.startBattle(5.0);

    EXPECT_GE(editor.getNPCCount(), 2u);
    EXPECT_LE(editor.getNPCCount(), 6u);
}

TEST(DungeonEditorTest, MapRenderingSmallCoords) {
    DungeonEditor editor;

    EXPECT_TRUE(editor.addNPC("Knight",   "K", 0, 0));
    EXPECT_TRUE(editor.addNPC("Squirrel", "S", 1, 1));
    EXPECT_TRUE(editor.addNPC("Pegasus",  "P", 1, 2));

    editor.printMap(10);
    SUCCEED();
}

TEST(DungeonEditorTest, MapRenderingScaledWorld) {
    DungeonEditor editor;

    EXPECT_TRUE(editor.addNPC("Knight",   "K1",   0,   0));
    EXPECT_TRUE(editor.addNPC("Squirrel", "S1", 500, 200));
    EXPECT_TRUE(editor.addNPC("Pegasus",  "P1", 900, 900));

    editor.printMap(10);
    SUCCEED();
}

TEST(DungeonEditorTest, BattleGridStress) {
    DungeonEditor editor;

    for (int x = 0; x < 5; ++x) {
        for (int y = 0; y < 5; ++y) {
            std::string kname = "K_" + std::to_string(x) + "_" + std::to_string(y);
            std::string sname = "S_" + std::to_string(x) + "_" + std::to_string(y);
            int baseX = x * 10;
            int baseY = y * 10;
            EXPECT_TRUE(editor.addNPC("Knight",   kname, baseX,     baseY));
            EXPECT_TRUE(editor.addNPC("Squirrel", sname, baseX + 1, baseY));
        }
    }

    EXPECT_EQ(editor.getNPCCount(), 50u);

    editor.startBattle(15.0);

    EXPECT_GE(editor.getNPCCount(), 25u);
    EXPECT_LE(editor.getNPCCount(), 50u);
}

TEST(DungeonEditorTest, BattleStressLogHuge) {
    DungeonEditor editor;

    for (int i = 0; i < 40; ++i) {
        std::string kname = "K_stress_" + std::to_string(i);
        std::string sname = "S_stress_" + std::to_string(i);
        int x = i * 3;
        int y = i % 5;

        EXPECT_TRUE(editor.addNPC("Knight",   kname, x,     y));
        EXPECT_TRUE(editor.addNPC("Squirrel", sname, x + 1, y));
    }

    EXPECT_EQ(editor.getNPCCount(), 80u);

    editor.startBattle(10.0);

    EXPECT_GE(editor.getNPCCount(), 40u);
    EXPECT_LE(editor.getNPCCount(), 80u);
}

TEST(DungeonEditorTest, MultipleRoundsDifferentEditors) {
    {
        DungeonEditor editor;
        for (int i = 0; i < 10; ++i) {
            EXPECT_TRUE(editor.addNPC("Knight",   "K_a_" + std::to_string(i), i * 2, 0));
            EXPECT_TRUE(editor.addNPC("Squirrel", "S_a_" + std::to_string(i), i * 2 + 1, 0));
        }
        editor.startBattle(5.0);
    }

    {
        DungeonEditor editor;
        for (int i = 0; i < 10; ++i) {
            EXPECT_TRUE(editor.addNPC("Knight",   "K_b_" + std::to_string(i), i * 4, 1));
            EXPECT_TRUE(editor.addNPC("Squirrel", "S_b_" + std::to_string(i), i * 4 + 1, 1));
        }
        editor.startBattle(8.0);
    }

    {
        DungeonEditor editor;
        for (int i = 0; i < 10; ++i) {
            EXPECT_TRUE(editor.addNPC("Knight",   "K_c_" + std::to_string(i), i * 6, 2));
            EXPECT_TRUE(editor.addNPC("Squirrel", "S_c_" + std::to_string(i), i * 6 + 1, 2));
        }
        editor.startBattle(12.0);
    }

    SUCCEED();
}
