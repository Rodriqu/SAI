#pragma once

namespace ENUM
{
	enum InputAIType { POSITION_Y, WAS_DB_JUMP, VERTICAL_VELOCITY, OB_TOP_HEIGHT, OB_LEFT, OB_HEIGHT};

	struct InputAI
	{
		float Value = 0;
		InputAIType Type;
	};
}

