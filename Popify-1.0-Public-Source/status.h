enum Issue { Offline, Idle, AudioMissing, CommandFailed, NoOutput, DeviceGone, ServiceOff, Muted, MixerError, NextBlocked, PreviousBlocked, ToggleFailed, ClipboardBusy, CopyFailed, MediaDenied, MediaError, MetadataMissing, Checking, IssueCount };
struct MessagePair { PCWSTR title,help,fi,tip; };
constexpr MessagePair statusMessages[]={
 {L"No Spotify found",L"Open the Spotify desktop app",finnish::noSpotifyFound,finnish::noSpotifyFoundHelp},
 {L"No playback",L"Start a track in Spotify",finnish::noPlayback,finnish::noPlaybackHelp},
 {L"No Spotify audio",L"Play audio on this PC",finnish::noSpotifyAudio,finnish::noSpotifyAudioHelp},
 {L"Command failed",L"Try again in Spotify",finnish::commandFailed,finnish::commandFailedHelp},
 {L"No audio output",L"Connect an audio device",finnish::noAudioOutput,finnish::noAudioOutputHelp},
 {L"Audio device lost",L"Check your output device",finnish::audioDeviceLost,finnish::audioDeviceLostHelp},
 {L"Audio service off",L"Start Windows Audio",finnish::audioServiceOff,finnish::audioServiceOffHelp},
 {L"Spotify is muted",L"Unmute it in Volume Mixer",finnish::spotifyIsMuted,finnish::spotifyIsMutedHelp},
 {L"Mixer unavailable",L"Check Windows audio settings",finnish::mixerUnavailable,finnish::mixerUnavailableHelp},
 {L"Cannot skip track",L"Next is unavailable in Spotify",finnish::cannotSkipTrack,finnish::cannotSkipTrackHelp},
 {L"Cannot go back",L"Previous is unavailable",finnish::cannotGoBack,finnish::cannotGoBackHelp},
 {L"Play/pause failed",L"Try playback in Spotify",finnish::playPauseFailed,finnish::playPauseFailedHelp},
 {L"Clipboard busy",L"Try copying again",finnish::clipboardBusy,finnish::clipboardBusyHelp},
 {L"Copy failed",L"Could not copy track details",finnish::copyFailed,finnish::copyFailedHelp},
 {L"Media access denied",L"Check Windows permissions",finnish::mediaAccessDenied,finnish::mediaAccessDeniedHelp},
 {L"Media unavailable",L"Reconnecting to Windows…",finnish::mediaUnavailable,finnish::mediaUnavailableHelp},
 {L"No track details",L"Spotify has not sent a title",finnish::noTrackDetails,finnish::noTrackDetailsHelp},
 {L"Finding Spotify…",L"Checking Windows playback",finnish::findingSpotify,finnish::findingSpotifyHelp}
};
static_assert(size(statusMessages)==IssueCount);
Track statusTrack(int code,bool en){
 if(code<0||code>=IssueCount)code=CommandFailed;
 auto& m=statusMessages[code];Track t{en?m.title:m.fi,en?m.help:m.tip};t.issue=code;return t;
}
Track currentTrack(Config const& c){
 if(!last.title.empty())return last;
 return statusTrack(last.issue<0?Checking:last.issue,c.english!=0);
}
