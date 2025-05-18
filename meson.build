project('crawl', ['c', 'cpp'])

pwd = meson.current_source_dir()
cc = meson.get_compiler('c')

m_dep = cc.find_library('m', required : true, disabler: true)
gl_dep = dependency('opengl', required: true, disabler: true)
sdl2_dep = dependency('SDL2', required: true, disabler: true)
sdl2_mixer_dep = dependency('SDL2_Mixer', required: true, disabler: true)
sdl2_image_dep = dependency('SDL2_image', required: true, disabler: true)
ncurses_dep = dependency('ncurses', required: true, disabler: true)

engine_files = [
]

game_files = [
	'source/abl-show.cc',
	'source/abyss.cc',
	'source/acr.cc',
	'source/beam.cc',
	'source/chardump.cc',
	'source/cloud.cc',
	'source/command.cc',
	'source/debug.cc',
	'source/decks.cc',
	'source/delay.cc',
	'source/describe.cc',
	'source/direct.cc',
	'source/dungeon.cc',
	'source/effects.cc',
	'source/fight.cc',
	'source/files.cc',
	'source/food.cc',
	'source/hiscores.cc',
	'source/initfile.cc',
	'source/insult.cc',
	'source/invent.cc',
	'source/itemname.cc',
	'source/items.cc',
	'source/item_use.cc',
	'source/it_use2.cc',
	'source/it_use3.cc',
	'source/lev-pand.cc',
	'source/liblinux.cc',
	'source/libutil.cc',
	'source/macro.cc',
	'source/MacString.cc',
	'source/maps.cc',
	'source/message.cc',
	'source/misc.cc',
	'source/mon-pick.cc',
	'source/monplace.cc',
	'source/monspeak.cc',
	'source/monstuff.cc',
	'source/mon-util.cc',
	'source/mstuff2.cc',
	'source/mutation.cc',
	'source/newgame.cc',
	'source/ouch.cc',
	'source/output.cc',
	'source/overmap.cc',
	'source/player.cc',
	'source/randart.cc',
	'source/religion.cc',
	'source/shopping.cc',
	'source/skills2.cc',
	'source/skills.cc',
	'source/spells1.cc',
	'source/spells2.cc',
	'source/spells3.cc',
	'source/spells4.cc',
	'source/spl-book.cc',
	'source/spl-cast.cc',
	'source/spl-util.cc',
	'source/stuff.cc',
	'source/tags.cc',
	'source/transfor.cc',
	'source/view.cc',
	'source/wpn-misc.cc',
	]

includes = include_directories(
    'source',
    './'
)

# if get_option('b_sanitize') == 'address'
    # add_project_arguments('-fsanitize=address', language: 'c')
    # add_project_link_arguments('-fsanitize=address', language: 'c')
# endif

executable('game',
    game_files,
    include_directories: [ includes ],
    c_args: ['-DLINUX', '-Wno-narrowing', '-Wno-overflow', '-Wno-format-truncation', '-Wno-unused-but-set-variable', '-Wno-parentheses', '-Wno-attributes', '-Wno-unused-parameter', '-Wno-unused-variable', '-Wno-char-subscripts'],
    cpp_args: ['-DLINUX', '-Wno-narrowing', '-Wno-overflow', '-Wno-format-truncation', '-Wno-unused-but-set-variable', '-Wno-parentheses', '-Wno-attributes', '-Wno-unused-parameter', '-Wno-unused-variable', '-Wno-char-subscripts'],
    dependencies: [ m_dep, sdl2_dep, sdl2_mixer_dep, sdl2_image_dep, gl_dep, ncurses_dep ]
)
