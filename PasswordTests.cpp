#include <gtest/gtest.h>
#include <cmath>
#include <algorithm>
#include <stdexcept>

#include "PasswordSettings.h"
#include "PasswordGenerator.h"
#include "PasswordAnalyzer.h"
#include "PasswordEvaluator.h"
#include "RecommendationGenerator.h"
#include "CharacterSets.h"

TEST(SettingsTest, DefaultSettings){
    PasswordSettings settings;

    EXPECT_EQ(settings.getLength(), 16);
    EXPECT_TRUE(settings.useLowercase());
    EXPECT_TRUE(settings.useUppercase());
    EXPECT_TRUE(settings.useDigits());
    EXPECT_TRUE(settings.useSpecial());
}

TEST(SettingsTest, CustomSettings){
    PasswordSettings settings(20, true, false, true, false);

    EXPECT_EQ(settings.getLength(), 20);
    EXPECT_TRUE(settings.useLowercase());
    EXPECT_FALSE(settings.useUppercase());
    EXPECT_TRUE(settings.useDigits());
    EXPECT_FALSE(settings.useSpecial());
}

TEST(SettingsTest, InvalidLength){
    EXPECT_THROW(PasswordSettings(0), std::invalid_argument);
    EXPECT_THROW(PasswordSettings(129), std::invalid_argument);
}

TEST(SettingsTest, NoGroups){
    EXPECT_THROW(
        PasswordSettings(16, false, false, false, false),
        std::invalid_argument
    );
}

TEST(SettingsTest, TooManyGroups){
    EXPECT_THROW(
        PasswordSettings(2, true, true, true, true),
        std::invalid_argument
    );
}

TEST(GeneratorTest, PasswordLength){
    PasswordSettings settings(20);
    PasswordGenerator generator;

    std::string password = generator.generate(settings);

    EXPECT_EQ(password.size(), 20);
}

TEST(GeneratorTest, OnlyDigits){
    PasswordSettings settings(16, false, false, true, false);
    PasswordGenerator generator;

    std::string password = generator.generate(settings);

    EXPECT_EQ(password.size(), 16);
    EXPECT_EQ(password.find_first_not_of(CharacterSets::DIGITS),
              std::string::npos);
}

TEST(GeneratorTest, AllGroups){
    PasswordSettings settings(16);
    PasswordGenerator generator;

    std::string password = generator.generate(settings);

    EXPECT_NE(password.find_first_of(CharacterSets::LOWERCASE), std::string::npos);
    EXPECT_NE(password.find_first_of(CharacterSets::UPPERCASE), std::string::npos);
    EXPECT_NE(password.find_first_of(CharacterSets::DIGITS), std::string::npos);
    EXPECT_NE(password.find_first_of(CharacterSets::SPECIAL), std::string::npos);
}

TEST(GeneratorTest, MaximumLength){
    PasswordSettings settings(128);
    PasswordGenerator generator;

    EXPECT_EQ(generator.generate(settings).size(), 128);
}

TEST(AnalyzerTest, CharacterCount){
    PasswordAnalyzer analyzer;
    PasswordAnalysis result = analyzer.analyze("Abc123!");

    EXPECT_EQ(result.length, 7);
    EXPECT_EQ(result.lowercaseCount, 2);
    EXPECT_EQ(result.uppercaseCount, 1);
    EXPECT_EQ(result.digitsCount, 3);
    EXPECT_EQ(result.specialCount, 1);
}

TEST(AnalyzerTest, UniqueCharacters){
    PasswordAnalyzer analyzer;
    PasswordAnalysis result = analyzer.analyze("aaabbc");

    EXPECT_EQ(result.uniqueCount, 3);
    EXPECT_DOUBLE_EQ(result.diversity, 0.5);
}

TEST(AnalyzerTest, AlphabetSize){
    PasswordAnalyzer analyzer;

    EXPECT_EQ(analyzer.analyze("abc").alphabetSize, 26);
    EXPECT_EQ(analyzer.analyze("123").alphabetSize, 10);
    EXPECT_EQ(analyzer.analyze("abc123").alphabetSize, 36);
    EXPECT_EQ(analyzer.analyze("Ab123!").alphabetSize, 94);
}

TEST(AnalyzerTest, Entropy){
    PasswordAnalyzer analyzer;
    PasswordAnalysis result = analyzer.analyze("abc123");

    EXPECT_NEAR(result.entropy, 31.01955, 0.0001);
}

TEST(AnalyzerTest, EmptyPassword){
    PasswordAnalyzer analyzer;
    PasswordAnalysis result = analyzer.analyze("");

    EXPECT_EQ(result.length, 0);
    EXPECT_EQ(result.alphabetSize, 0);
    EXPECT_DOUBLE_EQ(result.entropy, 0.0);
    EXPECT_DOUBLE_EQ(result.diversity, 0.0);
}

TEST(AnalyzerTest, UnsupportedCharacter){
    PasswordAnalyzer analyzer;

    EXPECT_THROW(analyzer.analyze("abc 123"), std::invalid_argument);
}

TEST(EvaluatorTest, DictionaryPassword){
    PasswordEvaluator evaluator("resources/common_passwords.txt");

    PasswordEvaluation result = evaluator.evaluate("password");

    EXPECT_TRUE(result.foundInDictionary);
    EXPECT_LT(result.score, 40.0);
}

TEST(EvaluatorTest, StrongPassword){
    PasswordEvaluator evaluator("resources/common_passwords.txt");

    PasswordEvaluation result = evaluator.evaluate("aK7!m9#Bp2Q$x4Nz");

    EXPECT_FALSE(result.foundInDictionary);
    EXPECT_DOUBLE_EQ(result.score, 100.0);
    EXPECT_EQ(result.level, StrengthLevel::ExtremelyStrong);
}

TEST(EvaluatorTest, ScoreFormula){
    PasswordEvaluator evaluator("resources/common_passwords.txt");

    PasswordEvaluation result = evaluator.evaluate("abc123");

    EXPECT_NEAR(result.score, 12.92481, 0.0001);
}

TEST(EvaluatorTest, EmptyPassword){
    PasswordEvaluator evaluator("resources/common_passwords.txt");

    PasswordEvaluation result = evaluator.evaluate("");

    EXPECT_DOUBLE_EQ(result.score, 0.0);
    EXPECT_EQ(result.level, StrengthLevel::ExtremelyWeak);
}

TEST(RecommendationTest, EmptyPassword){
    PasswordEvaluator evaluator("resources/common_passwords.txt");
    RecommendationGenerator generator;

    auto recommendations = generator.generate("", evaluator.evaluate(""));

    ASSERT_EQ(recommendations.size(), 1);
    EXPECT_EQ(recommendations[0], "Enter a non-empty password");
}

TEST(RecommendationTest, ShortPassword){
    PasswordEvaluator evaluator("resources/common_passwords.txt");
    RecommendationGenerator generator;

    std::string password = "Ab12";

    auto recommendations = generator.generate(password, evaluator.evaluate(password));

    EXPECT_NE(
        std::find(recommendations.begin(), recommendations.end(),
                  "Increase the password length"),
        recommendations.end()
    );
}

TEST(RecommendationTest, DigitSequence){
    PasswordEvaluator evaluator("resources/common_passwords.txt");
    RecommendationGenerator generator;

    std::string password = "Ab1234!";

    auto recommendations = generator.generate(password, evaluator.evaluate(password));

    EXPECT_NE(
        std::find(recommendations.begin(), recommendations.end(),
                  "Avoid consecutive letters and digits"),
        recommendations.end()
    );
}

TEST(RecommendationTest, LetterSequence){
    PasswordEvaluator evaluator("resources/common_passwords.txt");
    RecommendationGenerator generator;

    std::string password = "AbCd78!";

    auto recommendations = generator.generate(password, evaluator.evaluate(password));

    EXPECT_NE(
        std::find(recommendations.begin(), recommendations.end(),
                  "Avoid consecutive letters and digits"),
        recommendations.end()
    );
}

TEST(RecommendationTest, ReverseSequence){
    PasswordEvaluator evaluator("resources/common_passwords.txt");
    RecommendationGenerator generator;

    std::string password = "Ab9876!";

    auto recommendations = generator.generate(password, evaluator.evaluate(password));

    EXPECT_NE(
        std::find(recommendations.begin(), recommendations.end(),
                  "Avoid consecutive letters and digits"),
        recommendations.end()
    );
}

TEST(RecommendationTest, Date){
    PasswordEvaluator evaluator("resources/common_passwords.txt");
    RecommendationGenerator generator;

    std::string password = "Ab25.08.2005!";

    auto recommendations = generator.generate(password, evaluator.evaluate(password));

    EXPECT_NE(
        std::find(recommendations.begin(), recommendations.end(),
                  "Avoid dates and personal information"),
        recommendations.end()
    );
}

TEST(RecommendationTest, RepeatedCharacters){
    PasswordEvaluator evaluator("resources/common_passwords.txt");
    RecommendationGenerator generator;

    std::string password = "Ab7777!";

    auto recommendations = generator.generate(password, evaluator.evaluate(password));

    EXPECT_NE(
        std::find(recommendations.begin(), recommendations.end(),
                  "Avoid identical characters in a row"),
        recommendations.end()
    );
}


int main(int argc, char** argv){
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}