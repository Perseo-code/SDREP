# SDREP: Secure Data and Remote Execution Protocol
> ssh and sftp into one program plus an scripting library for server management

SDREP is an internet protocol designed to manage and maintain servers in general.
This program can:
- Open a terminal in the server
- Upload / Download files
- Execute python scripts (if you don't want this, change configuration in your server)
- Create notifications, events and see monitoring data.
Obviously, the user needs the password to the user they're logging into.

# Scripting
By seeing the docs (Not uploaded yet), you can write a script in python using the sdrep library. \
This lets you create lots of different things (A script for client, or for server)
I'll give you an example for both:
- Client: Get data from the server (CPU temperature, free memory...). Or, if you give enough permissions, you can do other things like getting all the files in one directory, to execute various commands, etc...

# Still no releases.
I'm still working in this project, and I haven't done much. When I get the first version running, I'll create the first release.

# Only linux
Unfortunately, I won't be adding support for any other operating system that's not linux in a lot of time.
