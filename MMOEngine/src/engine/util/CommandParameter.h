/*
** Copyright (C) 2007-2019 SWGEmu
** See file COPYING for copying conditions.
*/

#pragma once

#include "system/lang/String.h"

namespace engine {
  namespace util {

	class CommandParameter {
	public:
		enum ParameterType {
			STRING = 0,
			INTEGER = 1,
			FLOAT = 2,
			BOOLEAN = 3,
			OBJECTID = 4,
			COORDINATE = 5
		};

	private:
		String name;
		String description;
		ParameterType type;
		bool required;
		String defaultValue;

	public:
		CommandParameter()
			: type(STRING), required(false) {
		}

		CommandParameter(const String& name, ParameterType type, bool required = false,
				const String& description = "", const String& defaultValue = "")
			: name(name), description(description), type(type),
			  required(required), defaultValue(defaultValue) {
		}

		virtual ~CommandParameter() {
		}

		const String& getName() const {
			return name;
		}

		const String& getDescription() const {
			return description;
		}

		ParameterType getType() const {
			return type;
		}

		bool isRequired() const {
			return required;
		}

		const String& getDefaultValue() const {
			return defaultValue;
		}

		void setName(const String& n) {
			name = n;
		}

		void setDescription(const String& desc) {
			description = desc;
		}

		void setType(ParameterType t) {
			type = t;
		}

		void setRequired(bool req) {
			required = req;
		}

		void setDefaultValue(const String& val) {
			defaultValue = val;
		}

		static const char* getTypeName(ParameterType type) {
			switch (type) {
			case STRING:
				return "string";
			case INTEGER:
				return "integer";
			case FLOAT:
				return "float";
			case BOOLEAN:
				return "boolean";
			case OBJECTID:
				return "objectid";
			case COORDINATE:
				return "coordinate";
			default:
				return "unknown";
			}
		}
	};

  } // namespace util
} // namespace engine

using namespace engine::util;
