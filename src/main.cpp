#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <deque>

using namespace geode::prelude;

// First playable prototype: buffer an early jump press briefly, then apply it
// when the player lands. This is input buffering, not future-gameplay prediction.
namespace smartclick {
    struct PendingJump {
        bool player1;
        int ticksLeft;
        bool released;
    };

    constexpr int JUMP_BUTTON = 1;
}

class $modify(SmartClickBaseLayer, GJBaseGameLayer) {
    struct Fields {
        std::deque<smartclick::PendingJump> pending;
        bool applyingBufferedInput = false;
    };

    void handleButton(bool down, int button, bool player1) {
        auto* state = m_fields.self();

        const bool enabled = Mod::get()->getSettingValue<bool>("assist-enabled");
        if (!enabled || state->applyingBufferedInput || button != smartclick::JUMP_BUTTON) {
            GJBaseGameLayer::handleButton(down, button, player1);
            return;
        }

        auto* player = player1 ? m_player1 : m_player2;
        if (!player) {
            GJBaseGameLayer::handleButton(down, button, player1);
            return;
        }

        auto pending = state->pending.end();
        for (auto it = state->pending.begin(); it != state->pending.end(); ++it) {
            if (it->player1 == player1) {
                pending = it;
                break;
            }
        }

        // Keep the release paired with its buffered press.
        if (!down && pending != state->pending.end()) {
            pending->released = true;
            return;
        }

        // Only buffer a jump pressed while airborne. All other inputs pass through.
        if (down && !player->m_isDart && !player->m_isOnGround) {
            const int windowMs = Mod::get()->getSettingValue<int>("timing-window-ms");
            const int ticks = std::max(1, (windowMs * 240 + 999) / 1000);

            if (pending != state->pending.end()) {
                pending->ticksLeft = ticks;
                pending->released = false;
            } else {
                state->pending.push_back({player1, ticks, false});
            }
            return;
        }

        GJBaseGameLayer::handleButton(down, button, player1);
    }

    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        auto* state = m_fields.self();

        if (!Mod::get()->getSettingValue<bool>("assist-enabled")) {
            state->pending.clear();
            GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
            return;
        }

        for (auto it = state->pending.begin(); it != state->pending.end();) {
            auto* player = it->player1 ? m_player1 : m_player2;
            if (!player || player->m_isDead) {
                it = state->pending.erase(it);
                continue;
            }

            if (player->m_isOnGround && !player->m_isDart) {
                const bool released = it->released;
                const bool player1 = it->player1;

                state->applyingBufferedInput = true;
                GJBaseGameLayer::handleButton(true, smartclick::JUMP_BUTTON, player1);
                if (released) {
                    GJBaseGameLayer::handleButton(false, smartclick::JUMP_BUTTON, player1);
                }
                state->applyingBufferedInput = false;

                it = state->pending.erase(it);
                continue;
            }

            --it->ticksLeft;
            if (it->ticksLeft <= 0) {
                it = state->pending.erase(it);
            } else {
                ++it;
            }
        }

        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
    }
};

$on_mod(Loaded) {
    log::info("Smart Auto Click loaded: short early-jump buffer prototype ready.");
}
