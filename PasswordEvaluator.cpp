#include "PasswordEvaluator.h"

PasswordEvaluator::PasswordEvaluator(const std::string& dictionaryFilename): dictionary(std::make_shared<DictionaryCriterion>(dictionaryFilename )){
    criteria.push_back(std::make_shared<EntropyCriterion>());
    criteria.push_back(std::make_shared<DiversityCriterion>() );
    criteria.push_back(dictionary);
}

StrengthLevel PasswordEvaluator::determineLevel(double score) const{
    if (score < 20) return StrengthLevel::ExtremelyWeak;
    if (score < 30) return StrengthLevel::VeryWeak;
    if (score < 40) return StrengthLevel::Weak;
    if (score < 50) return StrengthLevel::BelowAverage;
    if (score < 60) return StrengthLevel::Average;
    if (score < 70) return StrengthLevel::AboveAverage;
    if (score < 80) return StrengthLevel::Strong;
    if (score < 90) return StrengthLevel::VeryStrong;

    return StrengthLevel::ExtremelyStrong;
}

PasswordEvaluation PasswordEvaluator::evaluate(const std::string& password) const{
    PasswordEvaluation result;

    result.foundInDictionary =dictionary->contains(password);
    result.analysis = analyzer.analyze(password);

    for (const auto& criterion : criteria){
        result.score = criterion->evaluate(password,result.analysis, result.score );
    }
    result.level = determineLevel(result.score);
    return result;
}