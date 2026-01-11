// src/DecisionTree.h - COMPLETE VERSION
#ifndef DECISIONTREE_H
#define DECISIONTREE_H

#include "Types.h"
#include <string>
#include <vector>
#include <memory>

// Choice structure
struct Choice {
    std::string text;
    std::string description;
    int energyCost;
    std::vector<StatEffect> effects;
    int nextNodeId;
    
    Choice() : energyCost(0), nextNodeId(-1) {}
    
    Choice(const std::string& t, const std::string& d, int ec, const std::vector<StatEffect>& e, int nid)
        : text(t), description(d), energyCost(ec), effects(e), nextNodeId(nid) {}
};

// Decision Node structure
struct DecisionNode {
    int id;
    std::string scenario;
    std::vector<Choice> choices;
    bool isEnding;
    std::string endingText;
    
    DecisionNode* left;
    DecisionNode* right;
    
    DecisionNode(int id, const std::string& scenario, bool isEnding = false)
        : id(id), scenario(scenario), isEnding(isEnding), left(nullptr), right(nullptr) {}
};

class DecisionTree {
private:
    DecisionNode* root;
    std::vector<DecisionNode*> allNodes;
    
    void cleanup(DecisionNode* node);
    DecisionNode* findNodeById(int id) const;
    
public:
    DecisionTree();
    ~DecisionTree();
    
    bool buildTree();
    DecisionNode* getStartNode() const { return root; }
    DecisionNode* getNodeById(int id) const;
    
    std::vector<Choice> getAvailableChoices(DecisionNode* node, const WolfStats& stats) const;
    DecisionNode* makeChoice(DecisionNode* fromNode, const Choice& choice) const;
    
    void addNode(DecisionNode* parent, DecisionNode* child, bool isLeft);
    int countNodes() const { return allNodes.size(); }
    
    // Tree traversal
    void printTree(DecisionNode* node, int depth = 0) const;
    
    // Helper methods
    std::vector<DecisionNode*> getAllEndings() const;
    std::vector<DecisionNode*> getPackRelatedNodes() const;
};

#endif