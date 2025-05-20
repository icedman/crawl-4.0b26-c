libimpact_sources = [
    'engine/platform.c',
    'engine/render.c',
    'engine/camera.c',
    'engine/utils.c',
    'engine/animation.c',
    'engine/image.c',
    'engine/input.c',
    'engine/trace.c',
    'engine/entity.c',
    'engine/engine.c',
    'engine/noise.c',
    'engine/font.c',
    'engine/json.c',
    'engine/sound.c',
    'engine/map.c',
    'impact.c',
]
libimpact = static_library('impact',
	libimpact_sources,
	c_args: [
    	'-DRENDER_SOFTWARE', '-DPLATFORM_SDL', '-Wno-unused-parameter', '-Wno-unused-variable',
    ],
	include_directories: include_directories(['.', './engine']),
    dependencies: [ m_dep, sdl2_dep, sdl2_mixer_dep, sdl2_image_dep, gl_dep ]
)