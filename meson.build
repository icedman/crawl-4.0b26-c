project('crawl', ['c'], version : '0.1')

pwd = meson.current_source_dir()
cc = meson.get_compiler('c')

m_dep = cc.find_library('m', required : true, disabler: true)
# gl_dep = dependency('opengl', required: true, disabler: true)
sdl2_dep = dependency('SDL2', required: true, disabler: true)
sdl2_mixer_dep = dependency('SDL2_Mixer', required: true, disabler: true)
sdl2_image_dep = dependency('SDL2_image', required: true, disabler: true)
ncurses_dep = dependency('ncurses', required: true, disabler: true)

crawl_files = [
	'source/abl-show.c',
	'source/abyss.c',
	'source/acr.c',
	'source/beam.c',
	'source/chardump.c',
	'source/cloud.c',
	'source/command.c',
	'source/debug.c',
	'source/decks.c',
	'source/delay.c',
	'source/describe.c',
	'source/direct.c',
	'source/dungeon.c',
	'source/effects.c',
	'source/fight.c',
	'source/files.c',
	'source/food.c',
	'source/hiscores.c',
	'source/initfile.c',
	'source/insult.c',
	'source/invent.c',
	'source/itemname.c',
	'source/items.c',
	'source/item_use.c',
	'source/it_use2.c',
	'source/it_use3.c',
	'source/lev-pand.c',
	'source/liblinux.c',
	'source/libimpact.c',
	'source/libutil.c',
	'source/macro.c',
	'source/MacString.c',
	'source/maps.c',
	'source/message.c',
	'source/misc.c',
	'source/mon-pick.c',
	'source/monplace.c',
	'source/monspeak.c',
	'source/monstuff.c',
	'source/mon-util.c',
	'source/mstuff2.c',
	'source/mutation.c',
	'source/newgame.c',
	'source/ouch.c',
	'source/output.c',
	'source/overmap.c',
	'source/player.c',
	'source/randart.c',
	'source/religion.c',
	'source/shopping.c',
	'source/skills2.c',
	'source/skills.c',
	'source/spells1.c',
	'source/spells2.c',
	'source/spells3.c',
	'source/spells4.c',
	'source/spl-book.c',
	'source/spl-cast.c',
	'source/spl-util.c',
	'source/stuff.c',
	'source/tags.c',
	'source/transfor.c',
	'source/view.c',
	'source/wpn-misc.c',
	]

includes = include_directories(
    'source',
    'impact',
    'impact/engine',
    './'
)

if get_option('sanitize') == 'address'
    add_project_arguments('-fsanitize=address', language: 'c')
    add_project_link_arguments('-fsanitize=address', language: 'c')
endif

subdir('impact')

executable('game',
    crawl_files,
    include_directories: [ includes ],
    c_args: ['-DLINUX', '-DIMPACT_ENGINE', '-Wno-int-to-pointer-cast', '-Wno-format', '-Wno-narrowing', '-Wno-overflow', '-Wno-format-truncation', '-Wno-unused-but-set-variable', '-Wno-parentheses', '-Wno-attributes', '-Wno-unused-parameter', '-Wno-unused-variable', '-Wno-char-subscripts'],
    dependencies: [ m_dep, sdl2_dep, sdl2_mixer_dep, sdl2_image_dep ],
    link_with: libimpact
)
