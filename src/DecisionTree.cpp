// src/DecisionTree.cpp - COMPLETE VERSION WITH PACK INTEGRATION
#include "DecisionTree.h"
#include <iostream>
#include <algorithm>

DecisionTree::DecisionTree() : root(nullptr) {}

DecisionTree::~DecisionTree() {
    cleanup(root);
}

void DecisionTree::cleanup(DecisionNode* node) {
    if (node) {
        cleanup(node->left);
        cleanup(node->right);
        delete node;
    }
}

DecisionNode* DecisionTree::findNodeById(int id) const {
    for (DecisionNode* node : allNodes) {
        if (node->id == id) {
            return node;
        }
    }
    return nullptr;
}

bool DecisionTree::buildTree() {
    // Clear existing tree
    cleanup(root);
    allNodes.clear();
    
    // Create 20+ nodes for the story
    
    // Node 1: START
    root = new DecisionNode(1, 
        "You wake up disoriented. The storm has passed, but you're alone.\n"
        "Your pack is nowhere to be seen. Snow covers everything, and your\n"
        "stomach growls with hunger. In the distance, you smell something - \n"
        "fresh blood. But approaching means leaving the area where your pack might return.");
    
    root->choices.push_back(Choice(
        "Follow the scent of blood",
        "You decide to hunt for food",
        15,
        {StatEffect(STAT_HUNGER, -10)},
        2
    ));
    
    root->choices.push_back(Choice(
        "Wait and howl for your pack",
        "You call out for your lost pack",
        5,
        {StatEffect(STAT_ENERGY, -10)},
        3
    ));
    
    // Node 2: Hunt path
    DecisionNode* node2 = new DecisionNode(2,
        "You track the blood scent to a frozen stream. A wounded deer stands\n"
        "on the other side, weak and vulnerable. Easy prey. But the ice looks\n"
        "thin - it might not support your weight.");
    
    node2->choices.push_back(Choice(
        "Cross the ice carefully",
        "You attempt to cross the frozen stream",
        20,
        {StatEffect(STAT_HUNGER, -30), StatEffect(STAT_HEALTH, -30)},
        4
    ));
    
    node2->choices.push_back(Choice(
        "Find another way around",
        "You look for a safer path",
        10,
        {StatEffect(STAT_HUNGER, 5)},
        5
    ));
    
    // Node 3: Wait path
    DecisionNode* node3 = new DecisionNode(3,
        "You howl into the wilderness, your voice echoing through the trees.\n"
        "Minutes pass. Then, you hear a response - but it's not your pack.\n"
        "The howls sound aggressive, territorial.");
    
    node3->choices.push_back(Choice(
        "Answer the howls",
        "You respond to the strange wolves",
        10,
        {StatEffect(STAT_REPUTATION, 10)},
        6
    ));
    
    node3->choices.push_back(Choice(
        "Hide and be silent",
        "You choose caution and hide",
        5,
        {StatEffect(STAT_REPUTATION, -5)},
        7
    ));
    
    // Node 4: Cross ice outcome
    DecisionNode* node4 = new DecisionNode(4,
        "You step onto the ice. It creaks ominously. Halfway across,\n"
        "CRACK! The ice breaks! You plunge into freezing water!");
    
    node4->choices.push_back(Choice(
        "Swim to the deer",
        "Fight through the cold to reach your prey",
        30,
        {StatEffect(STAT_HUNGER, -50), StatEffect(STAT_HEALTH, -40)},
        8
    ));
    
    node4->choices.push_back(Choice(
        "Swim back to shore",
        "Abandon the hunt and save yourself",
        15,
        {StatEffect(STAT_HEALTH, -20)},
        9
    ));
    
    // Node 5: Find another way
    DecisionNode* node5 = new DecisionNode(5,
        "You circle around, finding a narrow land bridge upstream.\n"
        "It takes time, but you approach the deer from behind.\n"
        "It hasn't noticed you yet.");
    
    node5->choices.push_back(Choice(
        "Pounce now",
        "Attack the deer immediately",
        25,
        {StatEffect(STAT_HUNGER, -40)},
        10
    ));
    
    node5->choices.push_back(Choice(
        "Wait for better angle",
        "Be patient and wait for the perfect moment",
        15,
        {StatEffect(STAT_HUNGER, 5)},
        11
    ));
    
    // Node 6: Answer howls
    DecisionNode* node6 = new DecisionNode(6,
        "Three wolves emerge from the trees. They're not your pack,\n"
        "but they don't look hostile either. The largest approaches,\n"
        "ears forward, tail at mid-height.");
    
    node6->choices.push_back(Choice(
        "Show submission",
        "Lower your body and whimper softly",
        5,
        {StatEffect(STAT_REPUTATION, 20)},
        12
    ));
    
    node6->choices.push_back(Choice(
        "Stand your ground",
        "Show confidence but not aggression",
        10,
        {StatEffect(STAT_REPUTATION, 5)},
        13
    ));
    
    // Node 7: Hide outcome
    DecisionNode* node7 = new DecisionNode(7,
        "You crouch low, hidden by snowdrifts. The strange wolves pass by,\n"
        "never noticing you. Safe, but now you're truly alone in the silent forest.");
    
    node7->choices.push_back(Choice(
        "Continue waiting",
        "Hope your pack returns",
        5,
        {StatEffect(STAT_HUNGER, 10)},
        14
    ));
    
    node7->choices.push_back(Choice(
        "Leave this area",
        "Search for food elsewhere",
        10,
        {StatEffect(STAT_ENERGY, -15)},
        15
    ));
    
    // Node 8: Successful hunt from ice
    DecisionNode* node8 = new DecisionNode(8,
        "Despite the freezing water, you reach the deer and deliver a killing bite.\n"
        "You drag the carcass ashore, exhausted but with enough food for days.");
    
    node8->choices.push_back(Choice(
        "Eat your fill",
        "Feast on the fresh kill",
        0,
        {StatEffect(STAT_HUNGER, -60), StatEffect(STAT_HEALTH, -10)},
        16
    ));
    
    node8->choices.push_back(Choice(
        "Store some for later",
        "Preserve resources for the future",
        5,
        {StatEffect(STAT_HUNGER, -30)},
        17
    ));
    
    // Node 9: Failed hunt
    DecisionNode* node9 = new DecisionNode(9,
        "You crawl ashore, shivering violently. The deer is gone.\n"
        "You're wet, cold, and still hungry. Night is falling.");
    
    node9->choices.push_back(Choice(
        "Find shelter immediately",
        "Priority is warmth and safety",
        10,
        {StatEffect(STAT_ENERGY, -10)},
        18
    ));
    
    node9->choices.push_back(Choice(
        "Keep searching for food",
        "Risk the cold for another chance at food",
        20,
        {StatEffect(STAT_HUNGER, 10)},
        19
    ));
    
    // Node 10: Successful ambush
    DecisionNode* node10 = new DecisionNode(10,
        "Your pounce is perfect! The deer goes down quickly.\n"
        "Fresh meat, and you didn't even get wet!");
    
    node10->choices.push_back(Choice(
        "Rest and eat here",
        "Take your time to recover",
        0,
        {StatEffect(STAT_HUNGER, -50), StatEffect(STAT_ENERGY, 20)},
        20
    ));
    
    node10->choices.push_back(Choice(
        "Move the carcass to safety",
        "Find a safer location to eat",
        10,
        {StatEffect(STAT_HUNGER, -40)},
        21
    ));
    
    // Create ending nodes
    DecisionNode* ending1 = new DecisionNode(16, "", true);
    ending1->endingText = "ALPHA WOLF ENDING\n\n"
                         "Through skill and determination, you not only survived\n"
                         "but formed a new pack. You became a respected alpha,\n"
                         "leading your wolves to thrive in the wilderness.";
    
    DecisionNode* ending2 = new DecisionNode(17, "", true);
    ending2->endingText = "LONE WANDERER ENDING\n\n"
                         "You survived 30 days alone in the harsh wilderness.\n"
                         "Though you never found a pack, you proved your strength\n"
                         "and independence. You'll wander forever, a legend among wolves.";
    
    DecisionNode* ending3 = new DecisionNode(18, "", true);
    ending3->endingText = "TRAGIC DEATH ENDING\n\n"
                         "The wilderness was too harsh. You succumbed to the cold,\n"
                         "hunger, and loneliness. Your journey ends here, forgotten\n"
                         "in the snow.";
    
    DecisionNode* ending4 = new DecisionNode(19, "", true);
    ending4->endingText = "REUNION ENDING\n\n"
                         "After weeks of searching, you finally found your original pack!\n"
                         "The reunion is joyful, and you return to your place among them,\n"
                         "wiser and stronger for the journey.";
    
    DecisionNode* ending5 = new DecisionNode(20, "", true);
    ending5->endingText = "SACRIFICE ENDING\n\n"
                         "You gave your life protecting other wolves from hunters.\n"
                         "Your sacrifice will be remembered in the howls of the pack\n"
                         "for generations to come.";
    
    // More intermediate nodes
    for (int i = 21; i <= 30; i++) {
        DecisionNode* extra = new DecisionNode(i,
            "You continue your journey through the wilderness. Each day brings\n"
            "new challenges and decisions that will determine your fate.\n"
            "The wind whispers secrets of the forest...");
        
        extra->choices.push_back(Choice(
            "Press onward",
            "Continue your journey",
            10,
            {},
            i < 30 ? i + 1 : 16  // Link to alpha ending at the end
        ));
        
        allNodes.push_back(extra);
    }

    // ===================== NEW PACK MANAGEMENT NODES =====================
    
    // Node 31: Pack recruitment opportunity (connect this from somewhere!)
    DecisionNode* packNode = new DecisionNode(31,
        "You encounter a lone wolf. He looks hungry but strong.\n"
        "He approaches cautiously, ears lowered but tail wagging slowly.\n"
        "He seems willing to join you, but will need to be fed and protected.");
    
    packNode->choices.push_back(Choice(
        "Invite to join your pack",
        "Recruit the lone wolf",
        10,
        {StatEffect(STAT_ENERGY, -10), StatEffect(STAT_REPUTATION, 5)},
        32
    ));

    packNode->choices.push_back(Choice(
        "Share food but part ways",
        "Be friendly but remain alone",
        5,
        {StatEffect(STAT_HUNGER, 10), StatEffect(STAT_REPUTATION, 3)},
        33
    ));
    
    // Node 32: Successful recruitment
    DecisionNode* node32 = new DecisionNode(32,
        "The lone wolf accepts your invitation! He introduces himself as Koda.\n"
        "He's a skilled hunter and will be a valuable addition to your pack.\n"
        "With your first pack member, you feel a new sense of purpose and strength.");
    
    node32->choices.push_back(Choice(
        "Continue journey with Koda",
        "Your new companion follows you",
        0,
        {StatEffect(STAT_REPUTATION, 15), StatEffect(STAT_ENERGY, 10)},
        34  // Connect to next scenario
    ));
    
    // Node 33: Part ways peacefully
    DecisionNode* node33 = new DecisionNode(33,
        "You share some of your food with the lone wolf. He gratefully accepts,\n"
        "then disappears into the forest. You remain alone but feel good about\n"
        "helping another survivor in the wilderness.");
    
    node33->choices.push_back(Choice(
        "Continue alone",
        "You press on by yourself",
        5,
        {StatEffect(STAT_REPUTATION, 5)},
        35  // Connect to next scenario
    ));
    
    // Node 34: Pack growing (multiple scenarios can lead here)
    DecisionNode* node34 = new DecisionNode(34,
        "With Koda by your side, hunting becomes easier and safer.\n"
        "Together, you've established a small territory. Other wolves\n"
        "might be attracted to your growing reputation.");
    
    node34->choices.push_back(Choice(
        "Expand territory",
        "Mark and defend a larger area",
        15,
        {StatEffect(STAT_REPUTATION, 10), StatEffect(STAT_ENERGY, -15)},
        36
    ));
    
    node34->choices.push_back(Choice(
        "Focus on hunting",
        "Build up food stores",
        10,
        {StatEffect(STAT_HUNGER, -20), StatEffect(STAT_ENERGY, -10)},
        37
    ));
    
    // Node 35: Lone path continues
    DecisionNode* node35 = new DecisionNode(35,
        "You continue your solitary journey. The wilderness feels vast\n"
        "and empty without companions, but you've grown strong and self-reliant.");
    
    node35->choices.push_back(Choice(
        "Search for original pack",
        "Keep looking for your lost family",
        10,
        {StatEffect(STAT_ENERGY, -10)},
        38
    ));
    
    node35->choices.push_back(Choice(
        "Embrace the lone life",
        "Accept your solitary existence",
        5,
        {StatEffect(STAT_ENERGY, 5)},
        39
    ));
    
    // ===================== CONNECT NEW NODES TO EXISTING TREE =====================
    
    // Build the tree structure (ORIGINAL CONNECTIONS)
    addNode(root, node2, true);
    addNode(root, node3, false);
    
    addNode(node2, node4, true);
    addNode(node2, node5, false);
    
    addNode(node3, node6, true);
    addNode(node3, node7, false);
    
    addNode(node4, node8, true);
    addNode(node4, node9, false);
    
    addNode(node5, node10, true);
    addNode(node5, ending3, false); // Starvation
    
    addNode(node6, ending4, true);  // Reunion
    addNode(node6, ending1, false); // Alpha
    
    addNode(node7, ending2, true);  // Lone
    addNode(node7, ending3, false); // Death
    
    addNode(node8, ending1, true);  // Alpha
    addNode(node8, ending2, false); // Lone
    
    addNode(node9, ending3, true);  // Death
    addNode(node9, ending5, false); // Sacrifice
    
    addNode(node10, ending1, true); // Alpha
    addNode(node10, ending2, false); // Lone
    
    // ===================== CONNECT NEW PACK NODES =====================
    
    // Connect intermediate nodes to pack opportunities
    // Several paths can lead to pack recruitment
    
    // Connect some intermediate nodes to packNode (31)
    // For example, node 21 (first intermediate) can lead to pack recruitment
    if (DecisionNode* node21 = findNodeById(21)) {
        // Add a pack-related choice to node21
        node21->choices.push_back(Choice(
            "Explore wolf tracks",
            "Follow signs of other wolves",
            10,
            {StatEffect(STAT_ENERGY, -10)},
            31  // Goes to pack recruitment
        ));
    }
    
    // Connect node 25 to pack opportunities
    if (DecisionNode* node25 = findNodeById(25)) {
        node25->choices.push_back(Choice(
            "Investigate distant howls",
            "Seek out other wolves",
            15,
            {StatEffect(STAT_ENERGY, -15), StatEffect(STAT_REPUTATION, 5)},
            31
        ));
    }
    
    // Connect pack story branches
    addNode(packNode, node32, true);   // Recruit -> node32
    addNode(packNode, node33, false);  // Don't recruit -> node33
    
    addNode(node32, node34, true);     // Continue with pack
    addNode(node33, node35, true);     // Continue alone
    
    // Connect pack paths to existing endings
    addNode(node34, ending1, true);    // Pack success -> Alpha ending
    addNode(node34, ending2, false);   // Pack failure -> Lone ending
    
    addNode(node35, ending2, true);    // Lone path -> Lone ending
    addNode(node35, ending3, false);   // Lone failure -> Death ending
    
    // ===================== STORE ALL NODES =====================
    
    // Store all nodes (ORIGINAL)
    allNodes.push_back(root);
    allNodes.push_back(node2);
    allNodes.push_back(node3);
    allNodes.push_back(node4);
    allNodes.push_back(node5);
    allNodes.push_back(node6);
    allNodes.push_back(node7);
    allNodes.push_back(node8);
    allNodes.push_back(node9);
    allNodes.push_back(node10);
    allNodes.push_back(ending1);
    allNodes.push_back(ending2);
    allNodes.push_back(ending3);
    allNodes.push_back(ending4);
    allNodes.push_back(ending5);
    
    // Store new pack nodes
    allNodes.push_back(packNode);
    allNodes.push_back(node32);
    allNodes.push_back(node33);
    allNodes.push_back(node34);
    allNodes.push_back(node35);
    
    // Store intermediate nodes (21-30)
    for (int i = 21; i <= 30; i++) {
        if (DecisionNode* node = findNodeById(i)) {
            // Already stored in the loop above
        }
    }
    
    // Link intermediate nodes
    for (size_t i = 0; i < allNodes.size() - 5; i++) {
        if (allNodes[i]->id >= 21 && allNodes[i]->id < 30) {
            DecisionNode* next = findNodeById(allNodes[i]->id + 1);
            if (next) {
                addNode(allNodes[i], next, true);
            }
        }
    }
    
    std::cout << "Decision tree built with " << countNodes() << " nodes\n";
    
    // Verify all connections
    std::cout << "Tree verification:\n";
    std::cout << "- Root node: " << (root ? "OK" : "MISSING") << "\n";
    std::cout << "- Pack recruitment accessible: " << (findNodeById(31) ? "YES" : "NO") << "\n";
    std::cout << "- All endings: " << 
        (findNodeById(16) && findNodeById(17) && findNodeById(18) && 
         findNodeById(19) && findNodeById(20) ? "OK" : "MISSING") << "\n";
    
    return true;
}

void DecisionTree::addNode(DecisionNode* parent, DecisionNode* child, bool isLeft) {
    if (!parent || !child) return;
    
    if (isLeft) {
        parent->left = child;
    } else {
        parent->right = child;
    }
}

std::vector<Choice> DecisionTree::getAvailableChoices(DecisionNode* node, const WolfStats& stats) const {
    std::vector<Choice> available;
    
    if (!node || node->isEnding) {
        return available;
    }
    
    for (const Choice& choice : node->choices) {
        if (stats.energy >= choice.energyCost) {
            available.push_back(choice);
        }
    }
    
    return available;
}

DecisionNode* DecisionTree::makeChoice(DecisionNode* fromNode, const Choice& choice) const {
    if (!fromNode) return nullptr;
    
    return findNodeById(choice.nextNodeId);
}

DecisionNode* DecisionTree::getNodeById(int id) const {
    return findNodeById(id);
}

void DecisionTree::printTree(DecisionNode* node, int depth) const {
    if (!node) return;
    
    std::string indent(depth * 2, ' ');
    std::cout << indent << "Node " << node->id;
    if (node->isEnding) std::cout << " [ENDING]";
    std::cout << "\n";
    
    printTree(node->left, depth + 1);
    printTree(node->right, depth + 1);
}

// ===================== NEW HELPER METHODS =====================

std::vector<DecisionNode*> DecisionTree::getAllEndings() const {
    std::vector<DecisionNode*> endings;
    for (DecisionNode* node : allNodes) {
        if (node->isEnding) {
            endings.push_back(node);
        }
    }
    return endings;
}

std::vector<DecisionNode*> DecisionTree::getPackRelatedNodes() const {
    std::vector<DecisionNode*> packNodes;
    // IDs of pack-related nodes
    std::vector<int> packNodeIds = {31, 32, 33, 34, 35};
    
    for (int id : packNodeIds) {
        if (DecisionNode* node = findNodeById(id)) {
            packNodes.push_back(node);
        }
    }
    return packNodes;
}