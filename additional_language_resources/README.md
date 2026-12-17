This directory contains additional language resources that can be used by DTWAIN.

---

## Creating Your Own Language Resources

If you want to create your own language resource, the following steps should be done:

1. Make a copy of **twainresourcestrings_english.txt**, and name the new file **twainresourcestrings_aaa.txt**.

2. Edit **twainresourcestrings_aaa.txt** using any text editor and change the English text to your language's equivalent wording. Save the changes using **UTF-8** encoding.

   Each nonblank line in the resource file consists of an integer resource ID followed by the resource string. Do not change the resource IDs when translating the resource strings.

3. Rename **twainresourcestrings_aaa.txt** by changing the "aaa" portion of the file name to something meaningful. For example, if the new file represents Swedish resources, a good name would be:

   **twainresourcestrings_swedish.txt**

   The part of the file name that represents the language (in the above case, "swedish") will be used in the DTWAIN API call **DTWAIN_LoadCustomStringResourcesA**.

4. It is recommended that you validate the new resource file using the **checkresources.py** utility described below. This utility can detect formatting errors, duplicate resource IDs, and other problems before the resource file is used by DTWAIN.

5. Make sure that the new resource file is located in the same directory as the other DTWAIN resources, i.e. where **twainresourcestrings_english.txt** is located during the running of your DTWAIN application.

6. Change your DTWAIN application to add the following API call (after `DTWAIN_SysInitialize` is called):

   **DTWAIN_LoadCustomStringResourcesA("swedish")**

   Note that the name parameter used in `DTWAIN_LoadCustomStringResourcesA` corresponds to the language portion of the resource file name.

---

## Missing or Empty Resource Strings

The English string resources are embedded within the DTWAIN DLL.

If a resource ID is missing from the currently selected custom resource file, or the corresponding resource string is empty, DTWAIN uses the English resource string embedded within the DLL.

Thus, it is not necessary for a custom resource file to contain every resource ID. A custom resource file may contain only those resource strings that you wish to translate or customize.

---

## Validating Resource Files Using checkresources.py

Starting with DTWAIN version 5.10.2, the **checkresources.py** utility is provided to assist in validating DTWAIN string resource files.

The utility checks for the following:

- Invalid or malformed resource entries.
- Invalid integer resource IDs.
- Resource IDs outside the signed 32-bit integer range.
- Duplicate resource IDs.
- Invalid UTF-8 encoding.
- Files that cannot be found or opened.

Empty descriptions and blank lines are permitted and are not considered errors.

The utility also reports the number of unique resource IDs, empty descriptions, and errors found in each resource file.

### Requirements

- Python 3 must be installed.
- No additional Python packages are required.
- The DTWAIN DLL is not required to run the utility.

Python is required only to run the resource file checker. It is not required for normal operation of DTWAIN.

### Usage

To check a single resource file:

```bat
python checkresources.py twainresourcestrings_swedish.txt
```

To check multiple resource files:

```bat
python checkresources.py twainresourcestrings_english.txt twainresourcestrings_swedish.txt
```

Wildcard expansion is supported, allowing multiple resource files to be checked using a single command.

To check all DTWAIN language resource files in the current directory:

```bat
python checkresources.py twainresourcestrings_*.txt
```

To check resource files located in another directory:

```bat
python checkresources.py "C:\DTWAIN\resources\twainresourcestrings_*.txt"
```

Multiple wildcard patterns and individual file names may also be specified in the same command.

If the Windows Python launcher is installed, `py -3` may be used instead of `python`.

For example:

```bat
py -3 checkresources.py twainresourcestrings_*.txt
```

### Return Codes

The utility returns the following exit codes:

| Exit code | Description |
| --- | --- |
| 0 | All specified resource files passed validation. |
| 1 | One or more validation errors occurred, a file could not be read, or a filename pattern did not match any files. |

These exit codes allow the utility to be incorporated into automated build, testing, and deployment scripts.

### Additional Notes

- The utility supports UTF-8 resource files with or without a Byte Order Mark (BOM).
- The utility does not modify any resource files.
- The utility can be used with both the 32-bit and 64-bit versions of DTWAIN.
- The utility does not verify the accuracy of translations or compare the resource IDs against the English resource file.

It is recommended that you run this utility whenever a resource file is created or modified.

---

## Testing Your Custom Language Resources

If everything goes well, you can test if the custom language resource has been loaded by calling [DTWAIN_SetTwainLog](http://www.dynarithmic.com/onlinehelp5/dtwain/dtwain_settwainlog.htm) and checking if the logging information shows up in the desired language.

You can also display the DTWAIN Select Source dialog using `DTWAIN_SelectSource2` and verify that the dialog title, labels, and buttons are displayed using the desired language resources.

---

## Resource File Naming Convention

In general, the name of the new resource file will be of the form:

```
twainresourcestrings_somename.txt
```

where **somename** represents the language or custom resource name. That string will be used in the `DTWAIN_LoadCustomStringResourcesA` function call.

---

### Can we submit language resources to you to place in the Git repository?

**Of course you can!**

Before submitting a new resource file, please validate it using the **checkresources.py** utility.

Open an [Issue](https://github.com/dynarithmic/twain_library/issues), attach the new resource file to the issue, and we will be happy to review it and place it in the repository for others to use.