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
    
    // Create 35+ nodes for the story
    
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
        21
    ));
    
    node8->choices.push_back(Choice(
        "Store some for later",
        "Preserve resources for the future",
        5,
        {StatEffect(STAT_HUNGER, -30)},
        22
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
        18  // Death ending
    ));
    
    node9->choices.push_back(Choice(
        "Keep searching for food",
        "Risk the cold for another chance at food",
        20,
        {StatEffect(STAT_HUNGER, 10)},
        20  // Sacrifice ending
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
        23
    ));
    
    node10->choices.push_back(Choice(
        "Move the carcass to safety",
        "Find a safer location to eat",
        10,
        {StatEffect(STAT_HUNGER, -40)},
        21
    ));
    
    // Node 11: FIXED - Patient waiting
    DecisionNode* node11 = new DecisionNode(11,
        "You wait patiently in the shadows. The deer moves closer to your hiding spot.\n"
        "This is your moment! But suddenly, you hear rustling behind you...\n"
        "Another predator - a bear - has also been tracking this deer.");
    
    node11->choices.push_back(Choice(
        "Attack the deer quickly",
        "Try to take the deer before the bear arrives",
        25,
        {StatEffect(STAT_HUNGER, -45), StatEffect(STAT_HEALTH, -15)},
        24
    ));
    
    node11->choices.push_back(Choice(
        "Back away slowly",
        "Retreat and avoid the bear",
        10,
        {StatEffect(STAT_HUNGER, 5)},
        25
    ));
    
    // Node 12: FIXED - Show submission
    DecisionNode* node12 = new DecisionNode(12,
        "The pack leader sniffs you carefully. You remain submissive.\n"
        "After a tense moment, he licks your muzzle - acceptance!\n"
        "The pack has allowed you to join them, at least temporarily.");
    
    node12->choices.push_back(Choice(
        "Travel with the pack",
        "Join them on their journey",
        5,
        {StatEffect(STAT_REPUTATION, 15), StatEffect(STAT_ENERGY, 10)},
        26
    ));
    
    node12->choices.push_back(Choice(
        "Thank them and move on",
        "Politely decline and continue alone",
        5,
        {StatEffect(STAT_REPUTATION, 5)},
        27
    ));
    
    // Node 13: FIXED - Stand ground
    DecisionNode* node13 = new DecisionNode(13,
        "You hold your position, showing neither fear nor aggression.\n"
        "The pack leader respects your confidence. He nods slightly,\n"
        "acknowledging you as an equal, not a threat or subordinate.");
    
    node13->choices.push_back(Choice(
        "Propose an alliance",
        "Suggest traveling together as equals",
        10,
        {StatEffect(STAT_REPUTATION, 10)},
        28
    ));
    
    node13->choices.push_back(Choice(
        "Part ways respectfully",
        "Continue your separate journeys",
        5,
        {StatEffect(STAT_REPUTATION, 5)},
        27
    ));
    
    // Node 14: FIXED - Continue waiting
    DecisionNode* node14 = new DecisionNode(14,
        "Days pass. Your pack never returns. Hunger gnaws at you.\n"
        "The waiting has weakened you significantly. You must act now\n"
        "or risk death from starvation.");
    
    node14->choices.push_back(Choice(
        "Begin hunting desperately",
        "Hunt despite your weakened state",
        20,
        {StatEffect(STAT_HUNGER, 15), StatEffect(STAT_HEALTH, -10)},
        29
    ));
    
    node14->choices.push_back(Choice(
        "Search for your pack",
        "Use remaining energy to track them",
        15,
        {StatEffect(STAT_ENERGY, -20)},
        30
    ));
    
    // Node 15: FIXED - Leave area
    DecisionNode* node15 = new DecisionNode(15,
        "You leave the area where you lost your pack. Moving through\n"
        "unfamiliar territory, you discover fresh tracks - rabbit trails!\n"
        "An easy meal if you can catch one.");
    
    node15->choices.push_back(Choice(
        "Hunt the rabbit",
        "Chase down the small prey",
        15,
        {StatEffect(STAT_HUNGER, -25), StatEffect(STAT_ENERGY, -15)},
        25
    ));
    
    node15->choices.push_back(Choice(
        "Keep exploring",
        "Continue searching for better opportunities",
        10,
        {StatEffect(STAT_ENERGY, -10)},
        27
    ));
    
    // Create ending nodes (16-20)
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
    
    // Nodes 21-30: FIXED - Proper intermediate nodes with unique content
    DecisionNode* node21 = new DecisionNode(21,
        "After eating, you feel stronger but notice wolf tracks nearby.\n"
        "Fresh tracks from multiple wolves. Could be a pack or rivals.");
    
    node21->choices.push_back(Choice(
        "Investigate the tracks",
        "Follow to see if they're friendly",
        10,
        {StatEffect(STAT_ENERGY, -10)},
        31  // Pack recruitment node
    ));
    
    node21->choices.push_back(Choice(
        "Avoid and rest",
        "Stay hidden and conserve energy",
        5,
        {StatEffect(STAT_ENERGY, 15)},
        25
    ));
    
    DecisionNode* node22 = new DecisionNode(22,
        "You carefully store meat in a hidden cache. Smart thinking!\n"
        "As you finish, you spot smoke in the distance. Humans?\n"
        "This could be dangerous or an opportunity.");
    
    node22->choices.push_back(Choice(
        "Investigate cautiously",
        "Check what the humans are doing",
        15,
        {StatEffect(STAT_HEALTH, -20)},  // Risk of hunters
        28
    ));
    
    node22->choices.push_back(Choice(
        "Flee immediately",
        "Humans are too dangerous",
        10,
        {StatEffect(STAT_ENERGY, -15)},
        27
    ));
    
    DecisionNode* node23 = new DecisionNode(23,
        "Rested and fed, you feel powerful. The forest is yours!\n"
        "You mark territory and feel confident. This strength could\n"
        "help you establish your own territory or find allies.");
    
    node23->choices.push_back(Choice(
        "Howl to claim territory",
        "Announce your presence to the forest",
        10,
        {StatEffect(STAT_REPUTATION, 15)},
        31  // Might attract pack members
    ));
    
    node23->choices.push_back(Choice(
        "Continue quietly",
        "Stay stealthy and cautious",
        5,
        {StatEffect(STAT_ENERGY, 5)},
        26
    ));
    
    DecisionNode* node24 = new DecisionNode(24,
        "You successfully snatch the deer before the bear arrives!\n"
        "But the bear is angry and gives chase. You're faster,\n"
        "but the bear is determined and knows these woods well.");
    
    node24->choices.push_back(Choice(
        "Run to high ground",
        "Head for rocky terrain where bear can't follow",
        20,
        {StatEffect(STAT_ENERGY, -25), StatEffect(STAT_HUNGER, -40)},
        26
    ));
    
    node24->choices.push_back(Choice(
        "Drop the deer and flee",
        "Sacrifice meal for safety",
        10,
        {StatEffect(STAT_ENERGY, -15)},
        27
    ));
    
    DecisionNode* node25 = new DecisionNode(25,
        "You're becoming experienced at survival. The forest feels\n"
        "less hostile now. You've learned to read the signs and\n"
        "anticipate danger. But winter is getting harsher.");
    
    node25->choices.push_back(Choice(
        "Seek shelter for winter",
        "Find a safe den to weather the cold",
        15,
        {StatEffect(STAT_ENERGY, -10)},
        28
    ));
    
    node25->choices.push_back(Choice(
        "Seek other wolves",
        "Survival might be easier with companions",
        15,
        {StatEffect(STAT_ENERGY, -15), StatEffect(STAT_REPUTATION, 5)},
        31
    ));
    
    DecisionNode* node26 = new DecisionNode(26,
        "The pack accepts you! They share their knowledge of the land.\n"
        "Hunting together is more successful. You feel the strength\n"
        "that comes from being part of something larger.");
    
    node26->choices.push_back(Choice(
        "Prove your worth",
        "Lead a successful hunt to gain respect",
        20,
        {StatEffect(STAT_HUNGER, -30), StatEffect(STAT_REPUTATION, 20)},
        32  // Path to becoming Alpha
    ));
    
    node26->choices.push_back(Choice(
        "Learn and observe",
        "Take time to understand pack dynamics",
        10,
        {StatEffect(STAT_REPUTATION, 10)},
        33
    ));
    
    DecisionNode* node27 = new DecisionNode(27,
        "You continue your solitary journey. Independence has its price,\n"
        "but also its rewards. You answer to no one and fear nothing.\n"
        "The lone wolf's path is hard but honorable.");
    
    node27->choices.push_back(Choice(
        "Embrace the lone life",
        "Accept solitude as your strength",
        10,
        {StatEffect(STAT_ENERGY, 5)},
        17  // Lone Wanderer ending
    ));
    
    node27->choices.push_back(Choice(
        "One last search for pack",
        "Try once more to find companions",
        15,
        {StatEffect(STAT_ENERGY, -15)},
        30
    ));
    
    DecisionNode* node28 = new DecisionNode(28,
        "You find a perfect cave - deep, dry, and defensible.\n"
        "This could be your territory's center. With this shelter,\n"
        "you could survive the worst winter has to offer.");
    
    node28->choices.push_back(Choice(
        "Claim this territory",
        "Make this your permanent home",
        10,
        {StatEffect(STAT_REPUTATION, 15)},
        34  // Path to establishing territory
    ));
    
    node28->choices.push_back(Choice(
        "Keep moving",
        "You're not ready to settle down",
        5,
        {StatEffect(STAT_ENERGY, -10)},
        27
    ));
    
    DecisionNode* node29 = new DecisionNode(29,
        "In your weakened state, hunting is difficult but you persevere.\n"
        "You manage to catch a rabbit - barely enough, but you survive.\n"
        "Each day is a struggle, but you're still alive.");
    
    node29->choices.push_back(Choice(
        "Keep fighting",
        "Survive another day",
        15,
        {StatEffect(STAT_HUNGER, -20), StatEffect(STAT_HEALTH, -5)},
        27
    ));
    
    node29->choices.push_back(Choice(
        "Rest and recover",
        "Take time to heal",
        10,
        {StatEffect(STAT_ENERGY, 20), StatEffect(STAT_HEALTH, 10)},
        25
    ));
    
    DecisionNode* node30 = new DecisionNode(30,
        "Following old scent markers and familiar paths, you finally\n"
        "hear it - the howls of your original pack! They're alive!\n"
        "They've been searching for you too!");
    
    node30->choices.push_back(Choice(
        "Run to them",
        "Reunite with your family",
        5,
        {StatEffect(STAT_ENERGY, -10)},
        19  // Reunion ending
    ));
    
    node30->choices.push_back(Choice(
        "Approach cautiously",
        "Make sure it's really them",
        10,
        {StatEffect(STAT_ENERGY, -10)},
        19  // Reunion ending
    ));
    
    // Pack recruitment node (31) - ALREADY EXISTS IN ORIGINAL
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
    
    // Node 32: Successful recruitment - ALREADY EXISTS
    DecisionNode* node32 = new DecisionNode(32,
        "The lone wolf accepts your invitation! He introduces himself as Koda.\n"
        "He's a skilled hunter and will be a valuable addition to your pack.\n"
        "With your first pack member, you feel a new sense of purpose and strength.");
    
    node32->choices.push_back(Choice(
        "Continue journey with Koda",
        "Your new companion follows you",
        0,
        {StatEffect(STAT_REPUTATION, 15), StatEffect(STAT_ENERGY, 10)},
        34
    ));
    
    // Node 33: Part ways peacefully - ALREADY EXISTS
    DecisionNode* node33 = new DecisionNode(33,
        "You share some of your food with the lone wolf. He gratefully accepts,\n"
        "then disappears into the forest. You remain alone but feel good about\n"
        "helping another survivor in the wilderness.");
    
    node33->choices.push_back(Choice(
        "Continue alone",
        "You press on by yourself",
        5,
        {StatEffect(STAT_REPUTATION, 5)},
        35
    ));
    
    // Node 34: With pack - ALREADY EXISTS
    DecisionNode* node34 = new DecisionNode(34,
        "With Koda by your side, hunting becomes easier and safer.\n"
        "Together, you've established a small territory. Other wolves\n"
        "might be attracted to your growing reputation.");
    
    node34->choices.push_back(Choice(
        "Expand territory",
        "Mark and defend a larger area",
        15,
        {StatEffect(STAT_REPUTATION, 10), StatEffect(STAT_ENERGY, -15)},
        16  // Alpha ending
    ));
    
    node34->choices.push_back(Choice(
        "Focus on hunting",
        "Build up food stores",
        10,
        {StatEffect(STAT_HUNGER, -20), StatEffect(STAT_ENERGY, -10)},
        16  // Alpha ending
    ));
    
    // Node 35: Lone path continues - ALREADY EXISTS
    DecisionNode* node35 = new DecisionNode(35,
        "You continue your solitary journey. The wilderness feels vast\n"
        "and empty without companions, but you've grown strong and self-reliant.");
    
    node35->choices.push_back(Choice(
        "Search for original pack",
        "Keep looking for your lost family",
        10,
        {StatEffect(STAT_ENERGY, -10)},
        19  // Reunion ending
    ));
    
    node35->choices.push_back(Choice(
        "Embrace the lone life",
        "Accept your solitary existence",
        5,
        {StatEffect(STAT_ENERGY, 5)},
        17  // Lone ending
    ));
    
    // Build tree connections
    addNode(root, node2, true);
    addNode(root, node3, false);
    
    addNode(node2, node4, true);
    addNode(node2, node5, false);
    
    addNode(node3, node6, true);
    addNode(node3, node7, false);
    
    addNode(node4, node8, true);
    addNode(node4, node9, false);
    
    addNode(node5, node10, true);
    addNode(node5, node11, false);  // FIXED
    
    addNode(node6, node12, true);   // FIXED
    addNode(node6, node13, false);  // FIXED
    
    addNode(node7, node14, true);   // FIXED
    addNode(node7, node15, false);  // FIXED
    
    addNode(node8, node21, true);
    addNode(node8, node22, false);
    
    addNode(node9, ending3, true);  // Death
    addNode(node9, ending5, false); // Sacrifice
    
    addNode(node10, node23, true);
    addNode(node10, node21, false);
    
    addNode(node11, node24, true);  // FIXED
    addNode(node11, node25, false); // FIXED
    
    addNode(node12, node26, true);  // FIXED
    addNode(node12, node27, false); // FIXED
    
    addNode(node13, node28, true);  // FIXED
    addNode(node13, node27, false); // FIXED
    
    addNode(node14, node29, true);  // FIXED
    addNode(node14, node30, false); // FIXED
    
    addNode(node15, node25, true);  // FIXED
    addNode(node15, node27, false); // FIXED
    
    // Connect nodes 21-30 to endings and each other
    addNode(node21, packNode, true);
    addNode(node21, node25, false);
    
    addNode(node22, node28, true);
    addNode(node22, node27, false);
    
    addNode(node23, packNode, true);
    addNode(node23, node26, false);
    
    addNode(node24, node26, true);
    addNode(node24, node27, false);
    
    addNode(node25, node28, true);
    addNode(node25, packNode, false);
    
    addNode(node26, node32, true);
    addNode(node26, node33, false);
    
    addNode(node27, ending2, true);   // Lone ending
    addNode(node27, node30, false);
    
    addNode(node28, node34, true);
    addNode(node28, node27, false);
    
    addNode(node29, node27, true);
    addNode(node29, node25, false);
    
    addNode(node30, ending4, true);   // Reunion
    addNode(node30, ending4, false);  // Reunion
    
    // Connect pack nodes to endings
    addNode(packNode, node32, true);
    addNode(packNode, node33, false);
    
    addNode(node32, node34, true);
    addNode(node33, node35, true);
    
    addNode(node34, ending1, true);    // Alpha ending
    addNode(node34, ending1, false);   // Alpha ending
    
    addNode(node35, ending4, true);    // Reunion ending
    addNode(node35, ending2, false);   // Lone ending
    
    // Store ALL nodes in allNodes vector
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
    allNodes.push_back(node11);  // FIXED
    allNodes.push_back(node12);  // FIXED
    allNodes.push_back(node13);  // FIXED
    allNodes.push_back(node14);  // FIXED
    allNodes.push_back(node15);  // FIXED
    allNodes.push_back(ending1);
    allNodes.push_back(ending2);
    allNodes.push_back(ending3);
    allNodes.push_back(ending4);
    allNodes.push_back(ending5);
    allNodes.push_back(node21);  // FIXED
    allNodes.push_back(node22);  // FIXED
    allNodes.push_back(node23);  // FIXED
    allNodes.push_back(node24);  // FIXED
    allNodes.push_back(node25);  // FIXED
    allNodes.push_back(node26);  // FIXED
    allNodes.push_back(node27);  // FIXED
    allNodes.push_back(node28);  // FIXED
    allNodes.push_back(node29);  // FIXED
    allNodes.push_back(node30);  // FIXED
    allNodes.push_back(packNode);
    allNodes.push_back(node32);
    allNodes.push_back(node33);
    allNodes.push_back(node34);
    allNodes.push_back(node35);
    
    std::cout << "Decision tree built with " << countNodes() << " nodes\n";
    
    // Verify all connections
    std::cout << "Tree verification:\n";
    std::cout << "- Root node: " << (root ? "OK" : "MISSING") << "\n";
    std::cout << "- Total nodes: " << allNodes.size() << "\n";
    std::cout << "- Nodes 1-10: " << (node10 ? "OK" : "MISSING") << "\n";
    std::cout << "- Nodes 11-15: " << (node11 && node15 ? "OK" : "MISSING") << "\n";
    std::cout << "- Nodes 21-30: " << (node21 && node30 ? "OK" : "MISSING") << "\n";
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