// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Esc, a phone's Back, on scfa-re's lobby screen. FAF's chat line has the keyboard there and takes the key for leaving
// the lobby: what is open on top closes first (data/scfa/lua/ui/lobby/lobby.lua), scfa-re's own dialogs, then FAF's
// popups (data/scfa/lua/ui/controls/popups/popup.lua). And FAF's Exit, which leaves the lobby once.

#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaLobbyHookSupport.h"

namespace
{
  class LuaLobbyEsc : public scfa_lua_tests::LuaLobbyHookFixture
  {
  protected:
    void SetUp() override
    {
      LuaLobbyHookFixture::SetUp();
      Run(R"(
        pressed = ''
        Popup = { __init = function(self, GUI, content) self.name = content end }
        function Open(name)
          local popup = { shown = true }
          function popup:IsHidden() return not self.shown end
          function popup:OnEscapePressed() pressed = pressed .. self.name .. ' ' self.destroyed = true end
          Popup.__init(popup, GUI, name)
          return popup
        end
      )");
      const std::string path = std::string(SCFA_HOOK_LUA_DIR) + "/ui/controls/popups/popup.lua";
      std::ifstream in(path, std::ios::binary);
      ASSERT_TRUE(in.good()) << path;
      Run(std::string{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()});
      Run(R"(
        lobbyImports['/lua/ui/controls/popups/popup.lua'] = { CloseNewest = CloseNewest }
        dialogs = 0
        lobbyImports['/scfa/modules/lua/ui/launcher/widgets.lua'] = {
          CloseNewest = function()
            if dialogs == 0 then return false end
            dialogs = dialogs - 1
            pressed = pressed .. 'ours '
            return true
          end,
        }
        ours = true
        room = {}
        lobbyImports['/scfa/modules/lua/ui/room/roomview.lua'] = {
          Wanted = function() return ours end, Create = function() end, Current = function() return room end,
        }
        GUI.chatEdit = { OnEscPressed = function(self, text) pressed = pressed .. 'leave? ' return true end }
        function Esc() return GUI.chatEdit:OnEscPressed('') end
      )");
    }
  };

  TEST_F(
    LuaLobbyEsc,
    ClosesWhatIsOnTopFirstAndAsksAboutLeavingLast
  )
  {
    Run("CreateUI(8) dialogs = 1 Open('presets') Open('question')");
    for (int press = 0; press < 4; ++press) {
      EXPECT_TRUE(Bool("return Esc()"));
    }
    EXPECT_EQ(Str("return pressed"), "ours question presets leave? ");
  }

  TEST_F(
    LuaLobbyEsc,
    PassesOverAPopupThatIsHiddenOrGone
  )
  {
    Run("CreateUI(8) Open('shown') Open('hidden').shown = false Open('gone').destroyed = true Esc() Esc()");
    EXPECT_EQ(Str("return pressed"), "shown leave? ");
  }

  /**
   * The main menu over the room: Esc returns to the room after the dialogs on top, never through FAF's leaving.
   */
  TEST_F(
    LuaLobbyEsc,
    TheMainMenuOverTheRoomGoesBeforeLeaving
  )
  {
    Run(R"(
      CreateUI(8)
      room.browser = { Escape = function() pressed = pressed .. 'menu ' room.browser = nil return true end }
      dialogs = 1
      Open('question')
    )");
    for (int press = 0; press < 4; ++press) {
      EXPECT_TRUE(Bool("return Esc()"));
    }
    EXPECT_EQ(Str("return pressed"), "ours question menu leave? ");
  }

  TEST_F(
    LuaLobbyEsc,
    StaysFafsOnFafsOwnScreen
  )
  {
    Run("ours = false CreateUI(8) Open('question') Esc()");
    EXPECT_EQ(Str("return pressed"), "leave? ");
  }

  class LuaLobbyExit : public scfa_lua_tests::LuaLobbyHookFixture
  {
  protected:
    /**
     * FAF's function (lobby.lua), whose last step leaves the program: the engine's way back to the launcher.
     */
    const char* BeforeHook() const override
    {
      return R"(
        closed, exits = 0, 0
        function ReturnToMenu(reconnect)
          if lobbyComm then
            lobbyComm:Destroy()
            lobbyComm = false
          end
          local exitfn = GUI.exitBehavior
          GUI:Destroy()
          GUI = false
          exitfn()
        end
        function Open()
          lobbyComm = { Destroy = function() closed = closed + 1 end }
          GUI = { Destroy = function() end, exitBehavior = function() exits = exits + 1 ReturnToMenu(false) end }
        end
      )";
    }
  };

  TEST_F(
    LuaLobbyExit,
    TheEngineClosesOnlyALobbyThatIsStillOpen
  )
  {
    Run("Open() ReturnToMenu(false)");
    EXPECT_EQ(Str("return closed .. ' ' .. exits"), "1 1");
    Run("Open() ReturnToMenu(false)"); // the next lobby
    EXPECT_EQ(Str("return closed .. ' ' .. exits"), "2 2");
  }

  /**
   * A lobby that ends before it opened: the hook and roomview.lua's window over FAF's windows, which take the mouse for
   * themselves (`captures`, as the engine keeps them: only the newest one's controls get a click or an unfocused key).
   */
  class LuaLobbyRefused : public scfa_lua_tests::LuaLobbyHookFixture
  {
  protected:
    const char* BeforeHook() const override
    {
      return R"(
        captures, left, told, said = {}, 0, {}, {}
        function LOG(text) table.insert(said, text) end
        function AddInputCapture(control) table.insert(captures, control) end
        function RemoveInputCapture(control)
          for i = table.getn(captures), 1, -1 do
            if captures[i] == control then table.remove(captures, i) end
          end
        end
        function Window()
          local window = { HandleEvent = function() return true end }
          function window:Destroy() self.destroyed = true RemoveInputCapture(self) end
          window.Close = window.Destroy
          return window
        end
        function FafWindow() local window = Window() AddInputCapture(window) return window end
        function Top() return captures[table.getn(captures)] end
        -- A click on the button of our window, and a key with no field focused.
        function Click(label)
          if Top() and Top() ~= shown.cover then return false end
          shown.buttons[label]()
          return true
        end
        function Key(code) return Top() and Top():HandleEvent({ Type = 'KeyDown', KeyCode = code }) or false end
        function LOC(text) return text end
        function LOCF(text, a) return string.format(text, a) end
        Strings = { Ejected = 'You have been ejected: %s', ConnectionFailed = 'Connection failed: %s' }
        function InitLobbyComm()
          lobbyComm = { EjectPeer = function(self, id, reason) told[id] = reason end }
          for _, event in { 'Ejected', 'ConnectionFailed' } do
            lobbyComm[event] = function() GUI.connectionFailedDialog = FafWindow() lobbyComm = nil end
          end
        end
        function ReturnToMenu() left = left + 1 end
        function FindNameForID() return nil end
        lobbyImports['/lua/version.lua'] = {
          GetVersionData = function() return '3841', 'FAF Develop', '483e23e35790' end,
        }
        FactionData = { Factions = { {}, {}, {}, {} } }
        MessageHandlers = { AddPlayer = { Reject = function(data) told[data.SenderID] = 'FAF' end } }
      )";
    }

    void SetUp() override
    {
      LuaLobbyHookFixture::SetUp();
      const std::string path = std::string(SCFA_LAUNCHER_LUA_DIR) + "/../room/roomview.lua";
      std::ifstream in(path, std::ios::binary);
      ASSERT_TRUE(in.good()) << path;
      const std::string room{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
      Run(
        R"(
        local real = import
        local any = function() return setmetatable({}, { __index = function() return function() end end }) end
        function import(path)
          if path == '/scfa/modules/lua/ui/core/ui.lua' then
            return { Dialog = function(root, spec)
              shown = { cover = Window(), buttons = {} }
              for _, node in spec.children do
                if node[1] == 'button' then shown.buttons[node.label] = node.onClick end
              end
              return shown.cover
            end }
          end
          if path == '/scfa/modules/lua/ui/launcher/lang.lua' then return { T = function(text) return text end } end
          if path == '/lua/ui/uiutil.lua' then return { VK_ESCAPE = 27 } end
          if path == '/scfa/modules/lua/ui/launcher/theme.lua' then
            return setmetatable({ Colors = {} }, { __index = function() return function() end end })
          end
          return lobbyImports[path] or any()
        end
        roomView = setmetatable({}, { __index = _G })
        local function Load()
      )" +
        room + R"(
          function UseView(view) current = view end
        end
        setfenv(Load, roomView)
        Load()
        lobbyImports['/scfa/modules/lua/ui/room/roomview.lua'] = roomView
        roomView.UseView({ root = { IsHidden = function() return false end } })
      )"
      );
    }
  };

  TEST_F(
    LuaLobbyRefused,
    TheButtonWorksWhenTheConnectWindowStillStands
  )
  {
    Run(R"(
      for turn, event in { 'Ejected', 'ConnectionFailed' } do
        InitLobbyComm()
        local connecting = FafWindow()
        GUI.connectdialog = connecting
        lobbyComm[event](lobbyComm, 'why')
        assert(connecting.destroyed and not GUI.connectdialog, event .. ': the connect window is gone')
        assert(Click('Back to the launcher') and left == turn, event .. ': the button leaves')
        assert(table.getn(captures) == 0, event .. ': the mouse is free again')
      end
    )");
  }

  /**
   * Any other window of FAF's, and the question about leaving: the button and Esc reach ours.
   */
  TEST_F(
    LuaLobbyRefused,
    OurWindowsTakeTheInputOverFafs
  )
  {
    Run(R"(
      FafWindow()
      assert(roomView.OnClosed('why', ReturnToMenu))
      assert(Key(27) and left == 1, 'Esc leaves')
      assert(roomView.OnClosed('why', ReturnToMenu))
      assert(Click('Back to the launcher') and left == 2)
      local yes, no = 0, 0
      local function Ask() roomView.ConfirmExit(function() yes = yes + 1 end, function() no = no + 1 end) end
      Ask()
      assert(Click('Leave') and yes == 1)
      Ask()
      assert(Key(27) and no == 1 and yes == 1, 'Esc stays')
      assert(table.getn(captures) == 1, 'only the window of FAF is left')
    )");
  }

  TEST_F(
    LuaLobbyRefused,
    TheHostSaysWhyAJoinWasRefused
  )
  {
    Run(R"(
      InitLobbyComm()
      local function Join(id, commit, clan, faction)
        MessageHandlers.AddPlayer.Reject({ SenderID = id, PlayerOptions = { PlayerName = 'Ann', PlayerClan = clan,
          Version = '3841', GameType = 'FAF Develop', Commit = commit, Faction = faction or 5 } })
      end
      Join('1', 'cf4051311aaa', '')
      assert(told['1'] == 'Game version mismatch: the host has FAF Develop 3841 (483e23e3), ' ..
        'you have FAF Develop 3841 (cf405131).', told['1'])
      -- The same files: FAF's words, and the log has the value.
      said = {}
      Join('2', '483e23e35790', 'long\nclan')
      assert(told['2'] == 'FAF')
      assert(table.getn(said) == 1 and string.find(said[1], 'PlayerClan=long?clan', 1, true), said[1])
      -- A faction that only the player's mods have; 5 is Random here.
      Join('4', '483e23e35790', '', 12)
      assert(string.find(told['4'], "doesn't know your faction (12).", 1, true), told['4'])
      -- Nothing usable in the message: refused as FAF does.
      MessageHandlers.AddPlayer.Reject({ SenderID = '3' })
      assert(told['3'] == 'FAF')
    )");
  }
} // namespace
