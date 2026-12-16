/*
	Develop menu
	Default configuration adapted from Abdullah Masood's Nilesoft Shell config
	(https://github.com/Abdullah-Masood-05/nilesoft-shell-config, MIT),
	itself based on the stock develop.nss.

	From that config: the menu only shows while SHIFT is held, and the
	machine-specific tools (reshack, peview, Web server under D:\config\...)
	are gone. Items for tools that are not installed are hidden.
*/
menu(mode="multiple" title=loc.develop vis=key.shift() sep=sep.bottom image=\uE26E)
{
	menu(mode="single" title=loc.editors image=\uE17A)
	{
		// Visual Studio Code: per-user install first, then per-machine.
		// Launched by full path so it works even when 'code' is not on PATH.
		$vscode_user = user.localappdata + '\Programs\Microsoft VS Code\Code.exe'
		$vscode_machine = sys.prog + '\Microsoft VS Code\Code.exe'
		$vscode = if(path.exists(vscode_user), vscode_user, if(path.exists(vscode_machine), vscode_machine, ''))
		item(where=length(vscode) > 0 and !(str.end(sel.raw, '.library-ms') or str.end(sel.path, '.library-ms')) title='Visual Studio Code' image=[\uE272, #22A7F2] cmd=vscode args='"@sel.path"')
		separator
		item(type='file' mode="single" title=loc.windows_notepad image cmd='@sys.bin\notepad.exe' args='"@sel.path"')
	}

	// Only when the .NET SDK/runtime is installed (machine-wide or per-user),
	// and not on a library (Documents, Pictures, ... under Libraries): that is
	// a .library-ms file, not a folder, so nothing can run in it. The same
	// goes for Visual Studio Code above.
	menu(where=!(str.end(sel.raw, '.library-ms') or str.end(sel.path, '.library-ms')) and (path.exists(sys.prog + '\dotnet\dotnet.exe') || path.exists(user.localappdata + '\Microsoft\dotnet\dotnet.exe'))
		mode="multiple" title='dotnet' image=\uE143)
	{
		item(title=loc.dotnet_run cmd-line='/K dotnet run' image=\uE149)
		item(title=loc.dotnet_watch cmd-line='/K dotnet watch')
		item(title=loc.dotnet_clean image=\uE0CE cmd-line='/K dotnet clean')
		separator
		item(title=loc.dotnet_build_debug cmd-line='/K dotnet build')
		item(title=loc.dotnet_build_release cmd-line='/K dotnet build -c release /p:DebugType=None')

		menu(mode="multiple" sep="both" title=loc.dotnet_publish image=\ue11f)
		{
			$publish='dotnet publish -r win-x64 -c release --output publish /*/p:CopyOutputSymbolsToPublishDirectory=false*/'
			item(title=loc.dotnet_publish_single_file sep="after" cmd-line='/K @publish --no-self-contained /p:PublishSingleFile=true')
			item(title=loc.dotnet_fdd cmd-line='/K @publish')
			item(title=loc.dotnet_fde cmd-line='/K @publish --self-contained false')
			item(title=loc.dotnet_scd cmd-line='/K @publish --self-contained true')
			item(title=loc.dotnet_single_file cmd-line='/K @publish /p:PublishSingleFile=true /p:PublishTrimmed=false')
			item(title=loc.dotnet_single_file_trimmed cmd-line='/K @publish /p:PublishSingleFile=true /p:PublishTrimmed=true')
		}
		
		item(title='ef migrations add InitialCreate' cmd-line='/K dotnet ef migrations add InitialCreate')
		item(title='ef database update' cmd-line='/K dotnet ef database update')
		separator
		item(title=loc.dotnet_help image=\uE136 cmd-line='/k dotnet -h')
		item(title=loc.dotnet_version cmd-line='/k dotnet --info')
	}
}