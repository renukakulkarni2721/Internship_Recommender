#include "../src/recsys/Preprocessor.h"
#include "../src/recsys/TfIdfVectorizer.h"
#include "../src/recsys/Similarity.h"
#include <iostream>
#include <cassert>
#include <cmath>

void testPreprocessor()
{
    std::cout << "Testing Preprocessor..." << std::endl;

    // Test normalization
    std::string text = "Hello, World! This is a TEST.";
    std::string normalized = recsys::Preprocessor::normalize(text);
    assert(normalized.find("hello") != std::string::npos);
    assert(normalized.find(",") == std::string::npos);

    // Test tokenization
    auto tokens = recsys::Preprocessor::tokenize("one two three");
    assert(tokens.size() == 3);
    assert(tokens[0] == "one");

    // Test stopword removal
    std::vector<std::string> words = {"the", "quick", "brown", "fox"};
    auto filtered = recsys::Preprocessor::removeStopwords(words);
    assert(filtered.size() == 3); // "the" should be removed

    // Test stemming
    assert(recsys::Preprocessor::stem("running") == "runn");
    assert(recsys::Preprocessor::stem("played") == "play");

    std::cout << "  ✓ Preprocessor tests passed" << std::endl;
}

void testTfIdfVectorizer()
{
    std::cout << "Testing TfIdfVectorizer..." << std::endl;

    std::vector<std::vector<std::string>> corpus = {
        {"hello", "world"},
        {"hello", "universe"},
        {"world", "universe"}};

    recsys::TfIdfVectorizer<std::string> vectorizer;
    auto vectors = vectorizer.fitTransform(corpus);

    assert(vectors.size() == 3);
    assert(vectorizer.vocabularySize() == 3); // hello, world, universe

    // Test transform
    std::vector<std::string> query = {"hello"};
    auto queryVec = vectorizer.transform(query);
    assert(!queryVec.empty());

    std::cout << "  ✓ TfIdfVectorizer tests passed" << std::endl;
}

void testSimilarity()
{
    std::cout << "Testing Similarity..." << std::endl;

    // Test cosine similarity with sparse vectors
    std::unordered_map<int, double> vec1 = {{0, 0.5}, {1, 0.5}};
    std::unordered_map<int, double> vec2 = {{0, 0.5}, {1, 0.5}};

    double sim = recsys::Similarity::cosine(vec1, vec2);
    assert(std::abs(sim - 0.5) < 0.1); // Should be high similarity

    // Test Jaccard similarity
    std::vector<std::string> set1 = {"a", "b", "c"};
    std::vector<std::string> set2 = {"b", "c", "d"};
    double jaccard = recsys::Similarity::jaccard(set1, set2);
    assert(jaccard > 0.4 && jaccard < 0.6); // 2/4 = 0.5

    std::cout << "  ✓ Similarity tests passed" << std::endl;
}

void testDatabase()
{
    std::cout << "Testing Database..." << std::endl;

    // Test with in-memory database
    db::Database testDb(":memory:");

    // Create table
    testDb.execute("CREATE TABLE test (id INTEGER PRIMARY KEY, name TEXT)");

    // Insert data
    auto stmt = testDb.prepare("INSERT INTO test (name) VALUES (?)");
    stmt->bind(1, "Alice");
    stmt->step();

    // Query data
    auto query = testDb.prepare("SELECT * FROM test WHERE name = ?");
    query->bind(1, "Alice");
    assert(query->step());
    assert(query->getString(1) == "Alice");

    std::cout << "  ✓ Database tests passed" << std::endl;
}

int main()
{
    std::cout << "\n=== Running Unit Tests ===\n"
              << std::endl;

    try
    {
        testPreprocessor();
        testTfIdfVectorizer();
        testSimilarity();
        testDatabase();

        std::cout << "\n✓ All tests passed!\n"
                  << std::endl;
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << "\n✗ Test failed: " << e.what() << std::endl;
        return 1;
    }
}
