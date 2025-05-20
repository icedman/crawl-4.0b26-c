cmake_minimum_required(VERSION 3.14)
set(CMAKE_C_STANDARD 11)

set(ENVSDK $ENV{PLAYDATE_SDK_PATH})


if (NOT ${ENVSDK} STREQUAL "")
	# Convert path from Windows
	file(TO_CMAKE_PATH ${ENVSDK} SDK)
else()
	execute_process(
			COMMAND bash -c "egrep '^\\s*SDKRoot' $HOME/.Playdate/config"
			COMMAND head -n 1
			COMMAND cut -c9-
			OUTPUT_VARIABLE SDK
			OUTPUT_STRIP_TRAILING_WHITESPACE
	)
endif()

if (NOT EXISTS ${SDK})
	message(FATAL_ERROR "SDK Path not found; set ENV value PLAYDATE_SDK_PATH")
	return()
endif()

if ($ENV{BUILD_DEVICE})
	include(${SDK}/C_API/buildsupport/arm.cmake)
endif()

set(CMAKE_CONFIGURATION_TYPES "Debug;Release")
set(CMAKE_XCODE_GENERATE_SCHEME TRUE)

# Game Name Customization
set(PLAYDATE_GAME_NAME crawl)
set(PLAYDATE_GAME_DEVICE crawl_DEVICE)

project(${PLAYDATE_GAME_NAME} C ASM)

file(GLOB CRAWL_FILES
	source/abl-show.c
	source/abyss.c
	source/acr.c
	source/beam.c
	source/chardump.c
	source/cloud.c
	source/command.c
	source/debug.c
	source/decks.c
	source/delay.c
	source/describe.c
	source/direct.c
	source/dungeon.c
	source/effects.c
	source/fight.c
	source/files.c
	source/food.c
	source/hiscores.c
	source/initfile.c
	source/insult.c
	source/invent.c
	source/itemname.c
	source/items.c
	source/item_use.c
	source/it_use2.c
	source/it_use3.c
	source/lev-pand.c
	source/liblinux.c
	source/libimpact.c
	source/libutil.c
	source/macro.c
	source/MacString.c
	source/maps.c
	source/message.c
	source/misc.c
	source/mon-pick.c
	source/monplace.c
	source/monspeak.c
	source/monstuff.c
	source/mon-util.c
	source/mstuff2.c
	source/mutation.c
	source/newgame.c
	source/ouch.c
	source/output.c
	source/overmap.c
	source/player.c
	source/randart.c
	source/religion.c
	source/shopping.c
	source/skills2.c
	source/skills.c
	source/spells1.c
	source/spells2.c
	source/spells3.c
	source/spells4.c
	source/spl-book.c
	source/spl-cast.c
	source/spl-util.c
	source/stuff.c
	source/tags.c
	source/transfor.c
	source/view.c
	source/wpn-misc.c
)

file(GLOB SRC_FILES
	impact/engine/platform.c
	impact/engine/render.c
	impact/engine/camera.c
	impact/engine/utils.c
	impact/engine/animation.c
	impact/engine/image.c
	impact/engine/input.c
	impact/engine/trace.c
	impact/engine/entity.c
	impact/engine/engine.c
	impact/engine/noise.c
	impact/engine/font.c
	impact/engine/json.c
	impact/engine/map.c
	impact/engine/sound.c
	impact/engine/sound.c
	impact/impact.c
)

if (TOOLCHAIN STREQUAL "armgcc")
	add_executable(${PLAYDATE_GAME_DEVICE}
	${CRAWL_FILES}
	${SRC_FILES}
	)
	target_include_directories(${PLAYDATE_GAME_DEVICE} 
		PRIVATE
		source
	    impact
	    impact/engine
	)
	target_compile_options(${PLAYDATE_GAME_DEVICE} PUBLIC -Wall -Wstrict-prototypes -Wno-unknown-pragmas -Wdouble-promotion -Wno-narrowing -Wno-overflow -Wno-unused-but-set-variable -Wno-char-subscripts -Wno-format-truncation -Wno-attributes -Wno-parenthesis -Wno-stringop-overflow)
	target_compile_definitions(${PLAYDATE_GAME_DEVICE} PUBLIC LINUX=1 IMPACT_ENGINE=1 PLATFORM_PLAYDATE=1 RENDER_PLAYDATE=1)
else()
	add_library(${PLAYDATE_GAME_NAME} SHARED
	${CRAWL_FILES}
	${SRC_FILES}
	)
	target_include_directories(${PLAYDATE_GAME_NAME} 
		PRIVATE
		source
	    impact
	    impact/engine
	)
	target_compile_options(${PLAYDATE_GAME_NAME} PUBLIC -Wall -Wstrict-prototypes -Wno-unknown-pragmas -Wdouble-promotion -Wno-narrowing -Wno-overflow -Wno-unused-but-set-variable -Wno-char-subscripts -Wno-format-truncation -Wno-attributes -Wno-parenthesis -Wno-stringop-overflow)
	target_compile_definitions(${PLAYDATE_GAME_NAME} PUBLIC LINUX=1 IMPACT_ENGINE=1 PLATFORM_PLAYDATE=1 RENDER_PLAYDATE=1)
endif()

include(${SDK}/C_API/buildsupport/playdate_game.cmake)

