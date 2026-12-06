#include "RE/Bethesda/TESBoundAnimObjects.h"

#include "RE/Bethesda/PlayerCharacter.h"
#include "RE/Bethesda/TESRace.h"

namespace RE
{
	bool TESNPC::ContainsKeyword(std::string_view a_editorID) const
	{
		if (ContainsKeywordString(a_editorID)) {
			return true;
		}
		if (const auto npcRace = GetFormRace(); npcRace && npcRace->ContainsKeywordString(a_editorID)) {
			return true;
		}
		return false;
	}

	bool TESNPC::HasApplicableKeywordString(std::string_view a_editorID) const
	{
		if (HasKeywordString(a_editorID)) {
			return true;
		}
		if (const auto npcRace = GetFormRace(); npcRace && npcRace->HasKeywordString(a_editorID)) {
			return true;
		}
		return false;
	}

	bool TESNPC::UsingAlternateHeadPartList() const
	{
		if (const auto player = PlayerCharacter::GetSingleton(); IsPlayer() && player) {
			if (!player->charGenRace || player->charGenRace == formRace) {
				return false;
			}
			const auto& map = GetAlternateHeadPartListMap();
			const auto it = map.find(player->GetNPC());
			return it != map.end() && it->second;
		} else {
			return originalRace && originalRace != formRace;
		}
	}
}
