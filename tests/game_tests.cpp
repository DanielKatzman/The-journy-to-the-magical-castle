// Build separately from main.cpp. Keep the checks enabled in Release builds.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "World.h"
#include "Pet.h"
#include "Potion.h"
#include "Sword.h"
#include <cassert>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

using Element = Skill::Element;
using Action = World::Action;
using Area = World::Area;
using Encounter = World::Encounter;
using Outcome = World::RewardOutcome;

namespace {
void testRewardEligibility() {
    Human hero("Level check", Element::WIND);
    const Sword* startingSword = &hero.getSword();
    const int startingPotions = hero.getPotionCount();
    assert(!hero.receiveReward(new Sword(7, 5, 2)));
    assert(&hero.getSword() == startingSword && hero.getAttackDamage() == 8);
    assert(!hero.receiveReward(new Potion(Potion::Effect::HEALTH, 12, 2)));
    assert(hero.getPotionCount() == startingPotions);

    hero += 50;
    assert(hero.getLevel() == 2);
    assert(hero.receiveReward(new Sword(7, 5, 2)));
    assert(hero.getSword().getMinimumLevel() == 2);
    assert(hero.receiveReward(new Potion(Potion::Effect::HEALTH, 12, 2)));
    assert(hero.getPotionCount() == startingPotions + 1);

    hero += 20;
    const int level = hero.getLevel();
    try { hero += -1; assert(false); }
    catch (const std::invalid_argument&) {}
    try { hero += INT_MAX; assert(false); }
    catch (const std::overflow_error&) {}
    assert(hero.getLevel() == level && hero.getExperience() == 20);
}

void testHero() {
    Human h("Ada", Element::WATER);
    assert(h.getLevel() == 1 && h.getHitPoints() == 30 && h.getMagic() == 10);
    assert(h.getExperience() == 0 && h.getPotionCount() == 2 && !h.getPet());
    assert(!h.drinkPotion(0) && !h.drinkPotion(1));
    assert(h.castSkill(Element::WATER) == 9 && h.castSkill(Element::WIND) == 6);
    assert(h.castSkill(Element::LIGHT) == 6 && h.getMagic() == 1);
    try { h.castSkill(Element::WATER); assert(false); }
    catch (const std::logic_error&) {}
    assert(h.getMagic() == 1 && h.getSword().getDurability() == 5);
    assert(h.drinkPotion(1) && h.getMagic() == 7);
    h -= 15;
    assert(h.drinkPotion(0) && h.getHitPoints() == 27 && h.getPotionCount() == 0);
    h += 120;
    assert(h.getLevel() == 3 && h.getExperience() == 20);
    assert(h.getHitPoints() == 30 && h.getMagic() == 10);

    for (int i = 0; i < 5; ++i)
        assert(h.normalAttackDamage() == 8);
    assert(h.normalAttackDamage() == 3 && h.getSword().getDurability() == 0);
    assert(h.receiveReward(new Sword(4)));
    assert(h.receiveReward(new Sword(6)));
    assert(!h.receiveReward(new Sword(5)));
    assert(!h.receiveReward(new Sword(6)));
    h.normalAttackDamage();
    assert(h.receiveReward(new Sword(6)));
    assert(h.getSword().getDurability() == 5);
    for (int i = 0; i < Human::MAX_POTIONS; ++i)
        assert(h.receiveReward(new Potion(Potion::Effect::HEALTH, 12)));
    assert(!h.receiveReward(new Potion(Potion::Effect::MAGIC, 6)));
    h -= 100;
    assert(!h.isAlive() && h.getHitPoints() == 0);
    h.revive();
    assert(h.isAlive() && h.getLevel() == 3 && h.getPotionCount() == 6);
}

void testLoot() {
    LootTable loot;
    assert(loot.isEmpty() && !loot.takeRandom(1));
    loot.generate();
    assert(loot.getRemaining() == 12);
    for (int i = 0; i < 9; ++i) {
        const Item* original[12];
        int size = loot.getRemaining();
        for (int j = 0; j < size; ++j)
            original[j] = &loot.getItem(j);
        Item* drop = loot.takeRandom(1);
        assert(drop && drop->getMinimumLevel() == 1);
        bool found = false;
        for (int j = 0; j < size; ++j)
            found = found || original[j] == drop;
        assert(found);
        delete drop;
    }
    assert(loot.getRemaining() == 3 && !loot.takeRandom(1));
    LootTable copy(loot);
    LootTable assigned;
    assigned.generate();
    assigned = copy;
    const LootTable& alias = assigned;
    assigned = alias;
    for (int i = 0; i < 3; ++i) {
        assert(&copy.getItem(i) != &loot.getItem(i));
        assert(&copy.getItem(i) != &assigned.getItem(i));
    }
    for (int i = 0; i < 3; ++i) {
        Item* item = loot.takeRandom(2);
        assert(item->getKind() == Item::Kind::SWORD);
        assert(static_cast<Sword*>(item)->getBonusDamage() == 7);
        delete item;
    }
    assert(!loot.takeRandom(10) && copy.getRemaining() == 3);
    copy.clear();
    assert(assigned.getRemaining() == 3);
}

void testInvalidActions() {
    World w;
    try { w.interactWith(0); assert(false); }
    catch (const std::logic_error&) {}
    w.newGame("Mira", Element::LIGHT);
    const Human* hero = w.getHero();
    try { w.newGame("   ", Element::WIND); assert(false); }
    catch (const std::invalid_argument&) {}
    try { w.chooseArea(Area::CASTLE); assert(false); }
    catch (const std::invalid_argument&) {}
    Monster outsider(w, Monster::Type::MOUSE, 5, 2);
    try { w.startBattle(outsider); assert(false); }
    catch (const std::invalid_argument&) {}
    Pet unownedPet(w);
    try { w.recruitPet(unownedPet); assert(false); }
    catch (const std::logic_error&) {}
    assert(!hero->getPet());
    assert(!outsider.claimReward());
    outsider -= 5;
    assert(outsider.claimReward() && !outsider.claimReward());

    w.interactWith(0);
    int hp = w.getTarget(0).getHitPoints();
    assert(!w.drinkPotion(0));
    try { w.interactWith(0); assert(false); }
    catch (const std::logic_error&) {}
    try { w.performTurn(Action::NORMAL_ATTACK, -1); assert(false); }
    catch (const std::out_of_range&) {}
    try { w.performTurn(static_cast<Action>(9), 0); assert(false); }
    catch (const std::invalid_argument&) {}
    assert(w.getHero() == hero && hero->getHitPoints() == 30);
    assert(hero->getMagic() == 10 && hero->getSword().getDurability() == 5);
    assert(hero->getPotionCount() == 2 && w.getTarget(0).getHitPoints() == hp);
    w.newGame("A new hero", Element::WATER);
    assert(!w.isBattleActive() && w.getLootTable().getRemaining() == 12);
}

int revivals = 0;
int wizardRevivals = 0;
int companions = 0;
int potionsUsed = 0;

void fight(World& w, Encounter expected, bool shortcut = false) {
    const Human* hero = w.getHero();
    const Pet* pet = hero->getPet();
    for (int attempt = 0; attempt < 100; ++attempt) {
        w.interactWith(expected == Encounter::KNIGHTS ? 2 : 0);
        assert(w.getActiveEncounter() == expected);
        int count = expected == Encounter::KNIGHTS ? 3 : 1;
        assert(w.getTargetCount() == count);
        for (int i = 0; i < count; ++i) {
            const Monster& enemy = w.getTarget(i);
            int penalty = expected == Encounter::CASTLE && shortcut ? 8 : 0;
            assert(enemy.getHitPoints() == enemy.getMaxHitPoints() - penalty);
            assert(!enemy.hasRewardBeenClaimed());
        }
        if (pet) {
            int hp = hero->getHitPoints();
            w.requestPetAssist();
            try { w.requestPetAssist(); assert(false); }
            catch (const std::logic_error&) {}
            try { w.performTurn(Action::NORMAL_ATTACK, count); assert(false); }
            catch (const std::out_of_range&) {}
            assert(pet->hasPendingAssist() && hero->getHitPoints() == hp);
        }
        int turns = 0;
        int living = count;
        while (w.isBattleActive()) {
            // Spread the first few attacks to exercise multi-enemy responses and revival.
            int index = 0;
            while (!w.getTarget(index).isAlive())
                ++index;
            if (count == 3 && attempt == 0 && turns < 3)
                index = turns;
            const Monster& enemy = w.getTarget(index);
            int oldHP = hero->getHitPoints();
            int oldLevel = hero->getLevel();
            int oldLoot = w.getLootTable().getRemaining();
            int oldXP = static_cast<int>(hero->getExperience());
            int oldWear = hero->getSword().getDurability();
            int oldBag = hero->getPotionCount();
            int oldMP = hero->getMagic();
            int retaliation = 0;
            for (int i = 0; i < count; ++i)
                if (w.getTarget(i).isAlive())
                    retaliation += w.getTarget(i).getAttackDamage();

            bool spell = hero->canCastSkill() && (attempt != 0 || count == 3);
            bool drink = count == 3 && turns == 1 && attempt == 0 && oldBag > 0 &&
                         (*hero)[0].getEffect() == Potion::Effect::HEALTH;
            int damage = spell ? hero->getSkill().damageAgainst(enemy.getWeakness())
                               : hero->getAttackDamage();
            if (pet && pet->hasPendingAssist())
                damage += 3;
            bool kill = !drink && damage >= enemy.getHitPoints();
            int gain = kill ? static_cast<int>(enemy.getExperienceReward()) : 0;
            if (kill) {
                --living;
                retaliation -= enemy.getAttackDamage();
            }
            int expectedHP = oldHP;
            if (drink) {
                expectedHP = oldHP + 12 > 30 ? 30 : oldHP + 12;
                assert(w.drinkPotion(0));
                ++potionsUsed;
            } else {
                Outcome reward = w.performTurn(spell ? Action::CAST_SKILL : Action::NORMAL_ATTACK, index);
                assert((reward != Outcome::NONE) == kill);
                if (reward == Outcome::POTION_ADDED)
                    assert(hero->getPotionCount() == oldBag + 1);
                if (reward == Outcome::POTION_BAG_FULL)
                    assert(oldBag == Human::MAX_POTIONS && hero->getPotionCount() == oldBag);
                if (reward == Outcome::NO_ELIGIBLE_ITEM)
                    assert(oldLoot == 0);
            }
            ++turns;
            assert(turns < 100);
            if (oldXP + gain >= 50)
                expectedHP = 30;
            expectedHP -= retaliation;
            assert(w.getHero() == hero && hero->getPet() == pet);
            assert(hero->getHitPoints() == (expectedHP > 0 ? expectedHP : 30));
            assert(hero->getLevel() == oldLevel + (oldXP + gain) / 50);
            assert(hero->getExperience() == (oldXP + gain) % 50);
            assert(w.getLootTable().getRemaining() == oldLoot - (kill && oldLoot > 0));
            if (!kill) {
                assert(hero->getPotionCount() == oldBag - drink);
                assert(hero->getSword().getDurability() ==
                       oldWear - (!drink && !spell && oldWear > 0));
            }
            if (expectedHP <= 0) {
                ++revivals;
                if (expected == Encounter::CASTLE)
                    ++wizardRevivals;
                assert(!w.isBattleActive() && hero->getMagic() == 10);
            } else if (oldXP + gain < 50) {
                assert(hero->getMagic() == oldMP - (spell && !drink ? 3 : 0));
            }
            if (kill && w.isBattleActive()) {
                assert(w.getTarget(index).hasRewardBeenClaimed());
                try { w.performTurn(Action::NORMAL_ATTACK, index); assert(false); }
                catch (const std::logic_error&) {}
                assert(hero->getHitPoints() == expectedHP);
            }
        }
        if (pet)
            assert(!pet->hasPendingAssist() && !pet->hasAssistedThisBattle());
        if (living == 0)
            return;
    }
    assert(false && "Encounter did not finish after 100 attempts");
}

void play(bool shortcut, Element element) {
    World w;
    w.newGame("Roei", element);
    fight(w, Encounter::FOREST);
    assert(w.isAreaUnlocked(Area::HILLS) && !w.isAreaUnlocked(Area::CASTLE));
    bool spark = w.getInteractionCount() == 1;
    w.chooseArea(Area::HILLS);
    w.chooseArea(Area::FOREST);
    assert(w.getInteractionCount() == (spark ? 1 : 0));
    if (spark) {
        w.interactWith(0);
        assert(w.getHero()->getPet() && w.getInteractionCount() == 0);
        ++companions;
    }
    w.chooseArea(Area::HILLS);
    fight(w, Encounter::KNIGHTS);
    assert(w.isAreaUnlocked(Area::CASTLE) && w.getInteractionCount() == 1);
    if (shortcut)
        fight(w, Encounter::GENERAL);
    assert(w.isGeneralDefeated() == shortcut && !w.hasEnteredCastle());
    w.chooseArea(Area::CASTLE);
    assert(w.hasEnteredCastle());
    w.chooseArea(Area::HILLS);
    assert(w.getInteractionCount() == 0);
    w.chooseArea(Area::CASTLE);
    fight(w, Encounter::CASTLE, shortcut);
    assert(w.hasWon() && !w.isBattleActive());
    try { w.drinkPotion(0); assert(false); }
    catch (const std::logic_error&) {}
    w.newGame("Restart", Element::WIND);
    assert(!w.hasWon() && !w.isAreaUnlocked(Area::HILLS) && !w.getHero()->getPet());
}
}

int main() {
    testRewardEligibility();
    testHero();
    testLoot();
    testInvalidActions();
    for (unsigned seed = 1; seed <= 600; ++seed) {
        std::srand(seed);
        play(seed % 2 == 0, static_cast<Element>(seed % 3));
    }
    assert(companions > 0 && companions < 600 && revivals > 0 && wizardRevivals > 0);
    assert(potionsUsed > 0);
    std::cout << "600 victories, " << companions << " companions, " << revivals
              << " revivals (" << wizardRevivals << " at the castle), "
              << potionsUsed << " combat potions.\n";
    return 0;
}
