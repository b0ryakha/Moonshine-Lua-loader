#pragma once
#include "Application.hpp"

namespace API
{
    static int mouse_is_pressed(lua_State* L) {
        LuaStack args(L, "mouse.is_pressed");

        if (args.size() == 1) {
            lua_pushboolean(L, sf::Mouse::isButtonPressed(static_cast<sf::Mouse::Button>(args.get<int>())));
            return 1;
        }

        if (args.empty()) {
            auto&& event = Application::instance()->event;

            if (event.type == sf::Event::MouseButtonPressed) {
                lua_pushinteger(L, event.mouseButton.button);
                return 1;
            }

            return 0;
        }

        args.error("Incorrect number of arguments!");
        return 0;
    }

    static int mouse_is_scrolling_up(lua_State* L) {
        auto& event = Application::instance()->event;

        if (event.type == sf::Event::MouseWheelScrolled && event.mouseWheelScroll.delta > 0.f) {
            event.mouseWheelScroll.delta = 0.f;
            lua_pushboolean(L, true);
            return 1;
        }

        lua_pushboolean(L, false);
        return 1;
    }

    static int mouse_is_scrolling_down(lua_State* L) {
        auto& event = Application::instance()->event;

        if (event.type == sf::Event::MouseWheelScrolled && event.mouseWheelScroll.delta < 0.f) {
            event.mouseWheelScroll.delta = 0.f;
            lua_pushboolean(L, true);
            return 1;
        }

        lua_pushboolean(L, false);
        return 1;
    }
}