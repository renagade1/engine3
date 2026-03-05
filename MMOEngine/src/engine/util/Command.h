/*
** Copyright (C) 2007-2019 SWGEmu
** See file COPYING for copying conditions.
*/

#pragma once

#include "system/lang/String.h"
#include "system/util/Vector.h"

#include "engine/util/CommandParameter.h"

namespace engine {
  namespace util {

	class Command {
	public:
		enum CommandCategory {
			GENERAL = 0,
			ADMIN = 1,
			COMBAT = 2,
			CRAFTING = 3,
			SOCIAL = 4,
			TRAVEL = 5,
			MISC = 6
		};

	private:
		String commandName;
		String description;
		CommandCategory category;
		bool requiresCharacter;
		int adminLevel;
		Vector<CommandParameter> parameters;

	public:
		Command()
			: category(GENERAL), requiresCharacter(true), adminLevel(0) {
		}

		virtual ~Command() {
		}

		virtual void execute() = 0;

		virtual void undo() = 0;

		// Metadata accessors

		const String& getCommandName() const {
			return commandName;
		}

		void setCommandName(const String& name) {
			commandName = name;
		}

		const String& getDescription() const {
			return description;
		}

		void setDescription(const String& desc) {
			description = desc;
		}

		CommandCategory getCategory() const {
			return category;
		}

		void setCategory(CommandCategory cat) {
			category = cat;
		}

		bool getRequiresCharacter() const {
			return requiresCharacter;
		}

		void setRequiresCharacter(bool requires) {
			requiresCharacter = requires;
		}

		int getAdminLevel() const {
			return adminLevel;
		}

		void setAdminLevel(int level) {
			adminLevel = level;
		}

		const Vector<CommandParameter>& getParameters() const {
			return parameters;
		}

		void addParameter(const CommandParameter& param) {
			parameters.add(param);
		}

		void addParameter(const String& name, CommandParameter::ParameterType type,
				bool required = false, const String& description = "",
				const String& defaultValue = "") {
			parameters.add(CommandParameter(name, type, required, description, defaultValue));
		}

		int getParameterCount() const {
			return parameters.size();
		}

		const CommandParameter& getParameter(int index) const {
			return parameters.get(index);
		}

		static const char* getCategoryName(CommandCategory cat) {
			switch (cat) {
			case GENERAL:
				return "general";
			case ADMIN:
				return "admin";
			case COMBAT:
				return "combat";
			case CRAFTING:
				return "crafting";
			case SOCIAL:
				return "social";
			case TRAVEL:
				return "travel";
			case MISC:
				return "misc";
			default:
				return "unknown";
			}
		}
	};

  } // namespace util
} // namespace engine

using namespace engine::util;
