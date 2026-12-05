#pragma once

namespace Magpie {

// Fork: tipos de hotkey de perfil
enum class ProfileShortcutKind {
	Scale,				// pantalla completa
	WindowedModeScale,	// en ventana
	ReducedScale		// pantalla completa a tamaño reducido (resto en negro)
};

struct Shortcut {
	bool operator==(const Shortcut&) const noexcept = default;

	bool IsEmpty() const noexcept;

	void Clear() noexcept;

	std::string ToString() const noexcept;

	// 0 表示无 Virtual Key
	uint8_t code = 0;

	bool win = false;
	bool ctrl = false;
	bool alt = false;
	bool shift = false;
};

}
