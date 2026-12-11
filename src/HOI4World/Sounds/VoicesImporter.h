#ifndef VOICES_IMPORTER_H
#define VOICES_IMPORTER_H



#include <filesystem>
#include <map>
#include <string>
#include <vector>



namespace HoI4
{

// The sounds of the infantry voices HoI4 knows, by voice (GER, for GER_infantry_idle) and then by sound effect type
// (infantry_idle).
using Voices = std::map<std::string, std::map<std::string, std::vector<std::string>>>;


// The sound folders of HoI4, of its installed DLCs, and of the converter's blank mod.
[[nodiscard]] std::vector<std::filesystem::path> getSoundFolders(const std::filesystem::path& hoi4Directory);

[[nodiscard]] Voices importVoices(const std::vector<std::filesystem::path>& soundFolders);

} // namespace HoI4



#endif // VOICES_IMPORTER_H
