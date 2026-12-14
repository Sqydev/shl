shl_token:
	meson setup build/shl_token --reconfigure -Dlib=shl_token
	meson compile -C build/shl_token
	just clangd-link build/shl_token

shl_string:
	meson setup build/shl_string --reconfigure -Dlib=shl_string
	meson compile -C build/shl_string
	just clangd-link build/shl_string

shl_cordor:
	meson setup build/shl_cordor --reconfigure -Dlib=shl_cordor
	meson compile -C build/shl_cordor
	just clangd-link build/shl_cordor

shl_system:
	meson setup build/shl_system --reconfigure -Dlib=shl_system
	meson compile -C build/shl_system
	just clangd-link build/shl_system

clangd-link DIR='':
	[ -z "{{DIR}}" ] || ln -sfn "{{DIR}}/compile_commands.json" compile_commands.json

clean:
	rm -rf build/ compile_commands.json compiled/ core .cache/

license-check:
	bash scripts/check_license.sh

license-fix:
	bash scripts/fix_license.sh
