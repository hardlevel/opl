---
applyTo: '**'
---
This an app for PS2 called Open PS2 Loader (OPL). It allows you to load games from a USB drive, network share (SMB), or internal HDD (if you have a PS2 with an HDD bay and a network adapter).

## Requirements
- A PlayStation 2 console (fat or slim)
- A USB drive (preferably USB 2.0 for better compatibility) or a network share (SMB)
- A memory card with Free McBoot installed (for easy OPL installation) or a modchip
- A copy of the OPL application (you can download it from the official OPL GitHub page or other trusted sources)
- Games in ISO format (if using USB or SMB)

# Instructions
- we are using a windows 11 computer
- there is a docker container named opl_build_tmp with ps2dev and ps2sdk available to compile, use it to compile the code. There's a bat script at the project's root named compile.bat to compile it easily. Just run it when you need to compile the code.

## Rules
- Use best practices for c++ when developing or modifying OPL.
- Follow the coding style and conventions used in the existing OPL codebase.
- Use descriptive names for variables, functions, and classes.
- Comment your code to explain complex logic or important sections.
- Create git branches for new features or bug fixes.
- Commit changes with clear and concise messages when the feature is complete.

## Objectives
- Add the smb2 or smb3 protocols for better performance and security. Not replacing smb1, but as an option.
- Add a option in the menu to run the disc inserted in the console, without the need to restart the console.
- Add support for additional file formats or compression methods for game ISOs. Like CHD.
- Make PS1 games run, without emulation, without popstarter, using the native resources of the console, must use images in iso and .bin/cue formats.
- A better APP management
- Possibility to use GSM with PS1 games and APPS
- Improve VMC creation with magic gate support
- Improve the game compatibility list and make games that is known to not work, work (Gun, Jack Chan Adventures).