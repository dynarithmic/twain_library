Here is a Perl example using the  [dtwainapi.pl](https://github.com/dynarithmic/twain_library/tree/master/programming_language_bindings/Perl) interface files that defines the DTWAIN constants and functions.  

The program gives an example of:

- Selecting a TWAIN device installed on your system 
- Setting up a callback to process DTWAIN notifications when acquiring images
- Displaying a list of all the capabilities available to the device
- Acquiring from the TWAIN device and saved as a BMP image.

```perl
#!/usr/bin/perl
use strict;
use warnings;
$|++;
use Win32::API;
use Win32::API::Callback;

# DTWAIN Constants.  See dtwainapi.pl file for these values
use constant DTWAIN_CONSTANT_DTWAIN_TN => 73;
use constant DTWAIN_USENATIVE => 1;
use constant DTWAIN_BMP => 100;
use constant DTWAIN_USELONGNAME => 64;
use constant DTWAIN_PT_DEFAULT => 1000;
use constant DTWAIN_DLG_SORTNAMES => 1;
use constant DTWAIN_DLG_CENTER => 2;
use constant DTWAIN_DLG_CENTER_SCREEN => 4;
use constant DTWAIN_DLG_HIGHLIGHTFIRST => 8192;
use constant DTWAIN_DLG_CENTER_CURRENT_MONITOR => 32768;

# DTWAIN Functions the app will use.  See DTWAINAPI.PL file for these values
my $dtwain_dllName = 'dtwain64.dll';  # This is for 64-bit Perl.  Change this to 'dtwain32.dll' for 32-bit Perl

# Get these function definitions from DTWAIN.PL
my $DTWAIN_AcquireFile = new Win32::API($dtwain_dllName, 'DTWAIN_AcquireFile', 'NPiiiiiiP', 'i');
my $DTWAIN_ArrayDestroy = new Win32::API($dtwain_dllName, 'DTWAIN_ArrayDestroy', 'N', 'i');
my $DTWAIN_ArrayGetAtLong = new Win32::API($dtwain_dllName, 'DTWAIN_ArrayGetAtLong', 'NiP', 'i');
my $DTWAIN_ArrayGetCount = new Win32::API($dtwain_dllName, 'DTWAIN_ArrayGetCount', 'N', 'i');
my $DTWAIN_EnumSupportedCapsEx = new Win32::API($dtwain_dllName, 'DTWAIN_EnumSupportedCapsEx', 'N', 'N');
my $DTWAIN_GetNameFromCapA = new Win32::API($dtwain_dllName, 'DTWAIN_GetNameFromCapA', 'iPi', 'i');
my $DTWAIN_GetSourceProductNameA = new Win32::API($dtwain_dllName, 'DTWAIN_GetSourceProductNameA', 'NPi', 'i');
my $DTWAIN_IsTwainAvailable = new Win32::API($dtwain_dllName, 'DTWAIN_IsTwainAvailable', '', 'i');
my $DTWAIN_SelectSource2 = new Win32::API($dtwain_dllName, 'DTWAIN_SelectSource2', 'NPiii', 'N');
my $DTWAIN_SysDestroy = new Win32::API($dtwain_dllName, 'DTWAIN_SysDestroy', '', 'i');
my $DTWAIN_SysInitialize = new Win32::API($dtwain_dllName, 'DTWAIN_SysInitialize', '', 'N');

# Notification functions.  K denotes a Win32::API::Callback object.
my $DTWAIN_SetCallback = new Win32::API($dtwain_dllName, 'DTWAIN_SetCallback', 'Ki', 'N');
my $DTWAIN_ClearCallback = new Win32::API($dtwain_dllName, 'DTWAIN_SetCallback', 'Ni', 'N');
my $DTWAIN_EnableMsgNotify = new Win32::API($dtwain_dllName, 'DTWAIN_EnableMsgNotify', 'i', 'i');
my $DTWAIN_GetTwainNameFromConstantA = new Win32::API($dtwain_dllName, 'DTWAIN_GetTwainNameFromConstantA', 'iiPi', 'i');
# Keep the callback object alive until DTWAIN has finished using it.
my $notification_callback = Win32::API::Callback->new(
    sub {
        my ($wParam, $lParam, $userData) = @_;
        my $buffer = "\0" x 256;
        $DTWAIN_GetTwainNameFromConstantA->Call(
            DTWAIN_CONSTANT_DTWAIN_TN, $wParam, $buffer, 256);
        my $notification_name = unpack('Z*', $buffer);
        if ($notification_name eq '')
        {
            $notification_name = 'DTWAIN internal notification';
        }
        printf "%s (%d)\n", $notification_name, $wParam;
        return 1;
    }, 'Nni', 'n');
# Start to use the DTWAIN functions
my $isAvail = $DTWAIN_IsTwainAvailable->Call();

if ( $isAvail == 1 )
{
    my $return = $DTWAIN_SysInitialize->Call();
    if ( $return)
    {
       $DTWAIN_SetCallback->Call($notification_callback, 0);
       $DTWAIN_EnableMsgNotify->Call(1);
       my $flags = DTWAIN_DLG_CENTER_CURRENT_MONITOR | DTWAIN_DLG_SORTNAMES | DTWAIN_DLG_HIGHLIGHTFIRST;
       my $TwainSource = $DTWAIN_SelectSource2->Call(0,                  # NULL parent HWND
                                                     0,             # ANSI title
                                                      0, 0,               # x, y (ignored when centering)
                                                      $flags);
       if ( $TwainSource != 0 )
       {
            # Display the product name of the Source
            my $mystrbuf = " " x 100;
            $DTWAIN_GetSourceProductNameA->Call($TwainSource, $mystrbuf, 100);
            print $mystrbuf;
        
            # Example usage of DTWAIN_ARRAY:
            # Get the device capabilities supported by the device
            #
            # Note: The DTWAIN_ARRAY, DTWAIN_SOURCE, DTWAIN_FRAME, and DTWAIN_RANGE are actually void pointers
            # so you have to use integers for these types.
            #
            my $dtwain_array = 0;

            # Note that the returned value is a DTWAIN_ARRAY.
            # For Perl, it is easier to use DTWAIN_EnumSupportedCapsEx, since there is
            # no need to pack/unpack an integer if DTWAIN_EnumSupportedCaps were used instead.
            $dtwain_array = $DTWAIN_EnumSupportedCapsEx->Call($TwainSource);

            # Get the number of items in the array
            my $arrcount = $DTWAIN_ArrayGetCount->Call($dtwain_array);

            print "\nThere are $arrcount device capabilities";

            #print each capability
            for (my $i = 0; $i < $arrcount; $i++) 
            {
               my $long_val = 0;

               # we pack/unpack here, since DTWAIN_ArrayGetAtLong requires a pointer to an integer
               # as the third argument.
               my $buffer = pack('i', $long_val); 
               $DTWAIN_ArrayGetAtLong->Call($dtwain_array, $i, $buffer);
               my $updated_value = unpack('i', $buffer);

               # Get the name of the capability that was found and print it out
               my $bufLen = $DTWAIN_GetNameFromCapA->Call($updated_value, $mystrbuf, 100);
               my $actual_string = substr($mystrbuf, 0, $bufLen);
               print "Capability ", $i+1, ": $actual_string  Value: $updated_value\n";
            }
            # Destroy the array when done
            $DTWAIN_ArrayDestroy->Call($dtwain_array);

            # Acquire the image
            $DTWAIN_AcquireFile->Call($TwainSource, 'testperl.bmp', DTWAIN_BMP, DTWAIN_USENATIVE + DTWAIN_USELONGNAME,
                                      DTWAIN_PT_DEFAULT, 1, 1, 1, 0);
       }
       $DTWAIN_EnableMsgNotify->Call(0);
       $DTWAIN_ClearCallback->Call(0, 0);
   }
   $DTWAIN_SysDestroy->Call();
}
```




