#pragma once
#include "lua_helper.hpp"

#include "Application.hpp"

namespace API
{
    static int keyboard_is_pressed(lua_State* L) {
        LuaStack args(L, "keyboard.is_pressed");

        if (args.size() == 1) {
            lua_pushboolean(L, sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(args.get<int>())));
            return 1;
        }

        if (args.empty()) {
            std::vector<LuaMultiValue_t> keys;
            keys.reserve(sf::Keyboard::KeyCount);

            for (int i = 0; i < sf::Keyboard::KeyCount; ++i) {
                if (sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(i)))
                    keys.emplace_back(lua_Number(i));
            }

            if (!keys.empty()) {
                lhelper:lhelper::push_table(L, keys);
                return 1;
            }

            return 0;
        }

        args.error("Incorrect number of arguments!");
        return 0;
    }

    static int keyboard_is_entered(lua_State* L) {
        LuaStack args(L, "keyboard.is_entered");

        if (!args.empty()) {
            args.error("Incorrect number of arguments!");
            return 0;
        }

        auto&& event = Application::instance()->event;

        if (event.type == sf::Event::TextEntered) {
            sf::String letter(event.text.unicode);
            auto utf8 = letter.toUtf8();

            lua_pushlstring(L, reinterpret_cast<const char*>(utf8.data()), utf8.size());
            return 1;
        }

        lua_pushboolean(L, false);
        return 1;
    }
}