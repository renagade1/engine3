/*
** Copyright (C) 2007-2019 SWGEmu
** See file COPYING for copying conditions.
*/

#pragma once

#include "system/lang/String.h"
#include "system/util/VectorMap.h"
#include "system/util/Vector.h"
#include "system/thread/ReadWriteLock.h"
#include "system/thread/Locker.h"
#include "system/thread/ReadLocker.h"

#include "engine/util/Singleton.h"
#include "engine/util/Command.h"
#include "engine/util/CommandParameter.h"
#include "engine/util/json_utils.h"

namespace engine {
  namespace util {

	class CommandRegistry : public Singleton<CommandRegistry> {
	private:
		VectorMap<String, Command*> commands;
		ReadWriteLock rwLock;

	public:
		CommandRegistry() {
			commands.setNullValue(nullptr);
		}

		~CommandRegistry() {
		}

		void registerCommand(Command* command) {
			Locker locker(&rwLock);

			commands.put(command->getCommandName(), command);
		}

		void unregisterCommand(const String& name) {
			Locker locker(&rwLock);

			commands.drop(name);
		}

		Command* getCommand(const String& name) {
			ReadLocker locker(&rwLock);

			if (!commands.contains(name))
				return nullptr;

			return commands.get(name);
		}

		bool hasCommand(const String& name) {
			ReadLocker locker(&rwLock);

			return commands.contains(name);
		}

		int getCommandCount() {
			ReadLocker locker(&rwLock);

			return commands.size();
		}

		/**
		 * Returns commands that can be executed without an active character session.
		 * These are commands available for offline/admin-website use.
		 */
		Vector<Command*> getOfflineCommands() {
			ReadLocker locker(&rwLock);

			Vector<Command*> result;

			for (int i = 0; i < commands.size(); ++i) {
				Command* cmd = commands.elementAt(i).getValue();

				if (cmd != nullptr && !cmd->getRequiresCharacter()) {
					result.add(cmd);
				}
			}

			return result;
		}

		/**
		 * Returns commands filtered by category.
		 */
		Vector<Command*> getCommandsByCategory(Command::CommandCategory category) {
			ReadLocker locker(&rwLock);

			Vector<Command*> result;

			for (int i = 0; i < commands.size(); ++i) {
				Command* cmd = commands.elementAt(i).getValue();

				if (cmd != nullptr && cmd->getCategory() == category) {
					result.add(cmd);
				}
			}

			return result;
		}

		/**
		 * Returns commands filtered by admin level.
		 */
		Vector<Command*> getCommandsByAdminLevel(int maxAdminLevel) {
			ReadLocker locker(&rwLock);

			Vector<Command*> result;

			for (int i = 0; i < commands.size(); ++i) {
				Command* cmd = commands.elementAt(i).getValue();

				if (cmd != nullptr && cmd->getAdminLevel() <= maxAdminLevel) {
					result.add(cmd);
				}
			}

			return result;
		}

		/**
		 * Serializes a single command's metadata to JSON for the admin UI.
		 */
		static nlohmann::json commandToJSON(const Command* command) {
			nlohmann::json j;

			j["name"] = command->getCommandName().toCharArray();
			j["description"] = command->getDescription().toCharArray();
			j["category"] = Command::getCategoryName(command->getCategory());
			j["requiresCharacter"] = command->getRequiresCharacter();
			j["adminLevel"] = command->getAdminLevel();

			nlohmann::json params = nlohmann::json::array();

			for (int i = 0; i < command->getParameterCount(); ++i) {
				const CommandParameter& param = command->getParameter(i);
				nlohmann::json p;

				p["name"] = param.getName().toCharArray();
				p["description"] = param.getDescription().toCharArray();
				p["type"] = CommandParameter::getTypeName(param.getType());
				p["required"] = param.isRequired();

				if (param.getDefaultValue().length() > 0) {
					p["defaultValue"] = param.getDefaultValue().toCharArray();
				}

				params.push_back(p);
			}

			j["parameters"] = params;

			return j;
		}

		/**
		 * Serializes all registered commands to JSON for the admin UI.
		 * Groups commands by category and indicates which are available offline.
		 */
		nlohmann::json toJSON() {
			ReadLocker locker(&rwLock);

			nlohmann::json result;
			result["commands"] = nlohmann::json::array();

			nlohmann::json categories = nlohmann::json::object();

			for (int i = 0; i < commands.size(); ++i) {
				Command* cmd = commands.elementAt(i).getValue();

				if (cmd == nullptr)
					continue;

				nlohmann::json cmdJson = commandToJSON(cmd);
				result["commands"].push_back(cmdJson);

				const char* catName = Command::getCategoryName(cmd->getCategory());
				if (!categories.contains(catName)) {
					categories[catName] = nlohmann::json::array();
				}
				categories[catName].push_back(cmdJson);
			}

			result["categories"] = categories;

			return result;
		}

		/**
		 * Serializes only offline-available commands to JSON for admin UI
		 * when no character session is active.
		 */
		nlohmann::json toOfflineJSON() {
			ReadLocker locker(&rwLock);

			nlohmann::json result;
			result["commands"] = nlohmann::json::array();
			result["offlineOnly"] = true;

			nlohmann::json categories = nlohmann::json::object();

			for (int i = 0; i < commands.size(); ++i) {
				Command* cmd = commands.elementAt(i).getValue();

				if (cmd == nullptr || cmd->getRequiresCharacter())
					continue;

				nlohmann::json cmdJson = commandToJSON(cmd);
				result["commands"].push_back(cmdJson);

				const char* catName = Command::getCategoryName(cmd->getCategory());
				if (!categories.contains(catName)) {
					categories[catName] = nlohmann::json::array();
				}
				categories[catName].push_back(cmdJson);
			}

			result["categories"] = categories;

			return result;
		}
	};

  } // namespace util
} // namespace engine

using namespace engine::util;
