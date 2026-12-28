#pragma once
#include "lua_helper.hpp"

#include "API/Objects/Vector2.hpp"
#include "API/Objects/Color.hpp"
#include "API/Objects/Sprite.hpp"

#include "Application.hpp"

#include <thread>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#elif defined(__linux__)
#include <xcb/xcb.h>
#include <cstdlib>
#endif

namespace API
{
    static int window_set_visible(lua_State* L) {
        LuaStack args(L, "window.set_visible");

        if (args.size() != 1)
            args.error("Incorrect number of arguments!");

        bool is_visible = args.get<bool>();

        Application::instance()->setVisible(is_visible);
        return 0;
    }

    static int window_close(lua_State* L) {
        Application::instance()->setNeedClose();
        luaL_error(L, "");
        return 0;
    }

    static int window_has_focus(lua_State* L) {
        lua_pushboolean(L, Application::instance()->hasFocus());
        return 1;
    }

    static int window_is_open(lua_State* L) {
        lua_pushboolean(L, Application::instance()->isOpen());
        return 1;
    }

    static int window_capture(lua_State* L) {
        LuaStack args(L, "window.capture");

        if (args.size() != 1 && args.size() != 5)
            args.error("Incorrect number of arguments!");

        const std::string path = args.get<std::string>();
        size_t x = args.size() == 5 ? args.get<size_t>() : 0u;
        size_t y = args.size() == 5 ? args.get<size_t>() : 0u;
        size_t w = args.size() == 5 ? args.get<size_t>() : 0u;
        size_t h = args.size() == 5 ? args.get<size_t>() : 0u;

        sf::Texture screenshot;
        screenshot.create(Application::instance()->getSize().x, Application::instance()->getSize().y);
        screenshot.update(*Application::instance());

        sf::Image image = screenshot.copyToImage();

        if (args.size() == 5) {
            x = std::min(static_cast<unsigned>(x), Application::instance()->getSize().x);
            y = std::min(static_cast<unsigned>(y), Application::instance()->getSize().y);
            w = std::min(static_cast<unsigned>(w), Application::instance()->getSize().x);
            h = std::min(static_cast<unsigned>(h), Application::instance()->getSize().y);

            sf::Image cropped;
            cropped.create(w, h);

            for (size_t i = 0; i < h; ++i) {
                for (size_t j = 0; j < w; ++j) {
                    cropped.setPixel(j, i, image.getPixel(j + x, i + y));
                }
            }

            image = std::move(cropped);
        }

        if (!image.saveToFile(path))
            args.error("Attempt to save a corrupted image!");

        return 0;
    }

    static int window_clear(lua_State* L) {
        LuaStack args(L, "window.clear");

        if (args.empty()) {
            Application::instance()->clear();
        }
        else if (args.size() == 1) {
            Application::instance()->clear(args.get<LuaUserdata, API::Color>(0));
        }
        else {
            args.error("Incorrect number of arguments!");
        }

        return 0;
    }

    static int window_display(lua_State* L) {
        Application::instance()->display();
        return 0;
    }

    static int window_get_size(lua_State* L) {
        lhelper::push_object<Vector2>(L, {
            lua_Number(Application::instance()->getSize().x),
            lua_Number(Application::instance()->getSize().y)
        });

        return 1;
    }

    static int window_set_size(lua_State* L) {
        LuaStack args(L, "window.set_size");

        if (args.size() != 2)
            args.error("Incorrect number of arguments!");

        const size_t width = args.get<size_t>();
        const size_t height = args.get<size_t>();

        Application::instance()->setSize(sf::Vector2u(width, height));
        return 0;
    }

    static int window_get_pos(lua_State* L) {
        lhelper::push_object<Vector2>(L, {
            lua_Number(Application::instance()->getPosition().x),
            lua_Number(Application::instance()->getPosition().y)
        });

        return 1;
    }

    static int window_set_pos(lua_State* L) {
        LuaStack args(L, "window.set_pos");

        if (args.size() != 2)
            args.error("Incorrect number of arguments!");

        Application::instance()->setPosition(sf::Vector2i(args.get<int>(0), args.get<int>(1)));
        return 0;
    }

    static int window_set_title(lua_State* L) {
        LuaStack args(L, "window.set_title");

        if (args.size() != 1)
            args.error("Incorrect number of arguments!");

        Application::instance()->setTitle(args.get<std::string>());
        return 0;
    }

    static int window_set_vsync(lua_State* L) {
        LuaStack args(L, "window.set_vsync");

        if (args.size() != 1)
            args.error("Incorrect number of arguments!");

        Application::instance()->setVerticalSyncEnabled(args.get<bool>());
        return 0;
    }

    static int window_set_frame_limit(lua_State* L) {
        LuaStack args(L, "window.set_frame_limit");

        if (args.size() != 1)
            args.error("Incorrect number of arguments!");

        Application::instance()->setFramerateLimit(args.get<size_t>());
        return 0;
    }

    static int window_sleep(lua_State* L) {
        LuaStack args(L, "window.sleep");

        if (args.size() != 1)
            args.error("Incorrect number of arguments!");

        std::this_thread::sleep_for(std::chrono::milliseconds(args.get<size_t>()));
        return 0;
    }

    static int window_await(lua_State* L) {
        while (Application::instance()->isOpen()) {
            if (Application::instance()->event.type == sf::Event::MouseButtonPressed || Application::instance()->event.type == sf::Event::KeyPressed)
                break;
        }

        return 0;
    }

    static int window_set_icon(lua_State* L) {
        LuaStack args(L, "window.set_icon");

        if (args.size() != 1)
            args.error("Incorrect number of arguments!");

        sf::Sprite sprite = args.get<LuaUserdata, API::Sprite>();
        const sf::Texture* texture = sprite.getTexture();

        Application::instance()->setIcon(texture->getSize().x, texture->getSize().y, texture->copyToImage().getPixelsPtr());
        return 0;
    }

    static int window_set_style(lua_State* L) {
        LuaStack args(L, "window.set_style");

        if (args.size() != 1)
            args.error("Incorrect number of arguments!");

        int style = args.get<int>();
        const auto old_size = Application::instance()->getOldSize();

        switch (style) {
            case 0:
                Application::instance()->setStyle(sf::VideoMode(old_size.x, old_size.y), sf::Style::Default);
                break;
            case 1:
                Application::instance()->setStyle(sf::VideoMode::getDesktopMode(), sf::Style::Fullscreen);
                break;
            case 2:
                Application::instance()->setStyle(sf::VideoMode(old_size.x, old_size.y), sf::Style::None);
                break;
            case 3:
                Application::instance()->setStyle(sf::VideoMode(old_size.x, old_size.y), sf::Style::Close);
                break;
            default:
                args.error("Unknown style!");
        }
        
        return 0;
    }

    static int window_minimize(lua_State* L) {
        LuaStack args(L, "window.minimize");
        bool ok = false;

        #ifdef _WIN32
        ok = SendNotifyMessage(Application::instance()->getSystemHandle(), WM_SYSCOMMAND, SC_MINIMIZE, 0) != 0;

        #elif defined(__linux__)
        int screenNumber = 0;
        xcb_connection_t* connection = xcb_connect(nullptr, &screenNumber);

        if (connection && !xcb_connection_has_error(connection)) {
            const xcb_setup_t* setup = xcb_get_setup(connection);
            xcb_screen_iterator_t screens = xcb_setup_roots_iterator(setup);

            for (int i = 0; i < screenNumber && screens.rem; ++i)
                xcb_screen_next(&screens);

            if (screens.rem) {
                const xcb_window_t root = screens.data->root;
                const xcb_window_t target = static_cast<xcb_window_t>(Application::instance()->getSystemHandle());

                constexpr char atomName[] = "WM_CHANGE_STATE";
                const auto atomCookie = xcb_intern_atom(connection, 0, sizeof(atomName) - 1, atomName);

                xcb_intern_atom_reply_t* atomReply = xcb_intern_atom_reply(connection, atomCookie, nullptr);

                if (atomReply) {
                    xcb_client_message_event_t event{};
                    event.response_type = XCB_CLIENT_MESSAGE;
                    event.format = 32;
                    event.window = target;
                    event.type = atomReply->atom;
                    event.data.data32[0] = 3; // IconicState

                    std::free(atomReply);

                    const auto sendCookie = xcb_send_event_checked(
                        connection,
                        0,
                        root,
                        XCB_EVENT_MASK_SUBSTRUCTURE_REDIRECT | XCB_EVENT_MASK_SUBSTRUCTURE_NOTIFY,
                        reinterpret_cast<const char*>(&event)
                    );

                    xcb_generic_error_t* error = xcb_request_check(connection, sendCookie);

                    ok = (error == nullptr);
                    if (error) std::free(error);

                    xcb_flush(connection);
                }
            }
        }

        if (connection) xcb_disconnect(connection);
        #endif

        if (!ok) args.error("Window could not be minimized!");

        return 0;
    }

    static int window_maximize(lua_State* L) {
        LuaStack args(L, "window.maximize");
        bool ok = false;

        #ifdef _WIN32
        ok = SendNotifyMessage(Application::instance()->getSystemHandle(), WM_SYSCOMMAND, SC_MAXIMIZE, 0) != 0;

        #elif defined(__linux__)
        int screenNumber = 0;
        xcb_connection_t* connection = xcb_connect(nullptr, &screenNumber);

        if (connection && !xcb_connection_has_error(connection)) {
            const xcb_setup_t* setup = xcb_get_setup(connection);
            xcb_screen_iterator_t screens = xcb_setup_roots_iterator(setup);

            for (int i = 0; i < screenNumber && screens.rem; ++i)
                xcb_screen_next(&screens);

            if (screens.rem) {
                const xcb_window_t root = screens.data->root;
                const xcb_window_t target = static_cast<xcb_window_t>(Application::instance()->getSystemHandle());

                constexpr char stateName[] = "_NET_WM_STATE";
                constexpr char maxVertName[] = "_NET_WM_STATE_MAXIMIZED_VERT";
                constexpr char maxHorzName[] = "_NET_WM_STATE_MAXIMIZED_HORZ";

                const auto stateCookie = xcb_intern_atom(connection, 0, sizeof(stateName) - 1, stateName);
                const auto maxVertCookie = xcb_intern_atom(connection, 0, sizeof(maxVertName) - 1, maxVertName);
                const auto maxHorzCookie = xcb_intern_atom(connection, 0, sizeof(maxHorzName) - 1, maxHorzName);

                xcb_intern_atom_reply_t* stateReply = xcb_intern_atom_reply(connection, stateCookie, nullptr);
                xcb_intern_atom_reply_t* maxVertReply = xcb_intern_atom_reply(connection, maxVertCookie, nullptr);
                xcb_intern_atom_reply_t* maxHorzReply = xcb_intern_atom_reply(connection, maxHorzCookie, nullptr);

                if (stateReply && maxVertReply && maxHorzReply) {
                    xcb_client_message_event_t event{};
                    event.response_type = XCB_CLIENT_MESSAGE;
                    event.format = 32;
                    event.window = target;
                    event.type = stateReply->atom;

                    event.data.data32[0] = 1; // _NET_WM_STATE_ADD
                    event.data.data32[1] = maxVertReply->atom;
                    event.data.data32[2] = maxHorzReply->atom;
                    event.data.data32[3] = 1; // Source indication: application

                    const auto sendCookie = xcb_send_event_checked(
                        connection,
                        0,
                        root,
                        XCB_EVENT_MASK_SUBSTRUCTURE_REDIRECT | XCB_EVENT_MASK_SUBSTRUCTURE_NOTIFY,
                        reinterpret_cast<const char*>(&event)
                    );

                    xcb_generic_error_t* error = xcb_request_check(connection, sendCookie);

                    ok = (error == nullptr);
                    if (error) std::free(error);
                }

                if (stateReply) std::free(stateReply);
                if (maxVertReply) std::free(maxVertReply);
                if (maxHorzReply) std::free(maxHorzReply);

                xcb_flush(connection);
            }
        }

        if (connection) xcb_disconnect(connection);
        #endif

        if (!ok) args.error("Window could not be maximized!");

        return 0;
    }
}