/* See LICENSE file for copyright and license details. */

/* interval between updates (in ms) */
const unsigned int interval = 1000;

/* text to show if no value can be retrieved */
static const char unknown_str[] = "";

/* maximum output string length */
#define MAXLEN 2048

/*
 * function            description                     argument (example)
 *
 * battery_perc        battery percentage              battery name (BAT0)
 *                                                     NULL on OpenBSD/FreeBSD
 * battery_remaining   battery remaining HH:MM         battery name (BAT0)
 *                                                     NULL on OpenBSD/FreeBSD
 * battery_state       battery charging state          battery name (BAT0)
 *                                                     NULL on OpenBSD/FreeBSD
 * cat                 read arbitrary file             path
 * cpu_freq            cpu frequency in MHz            NULL
 * cpu_perc            cpu usage in percent            NULL
 * datetime            date and time                   format string (%F %T)
 * disk_free           free disk space in GB           mountpoint path (/)
 * disk_perc           disk usage in percent           mountpoint path (/)
 * disk_total          total disk space in GB          mountpoint path (/)
 * disk_used           used disk space in GB           mountpoint path (/)
 * entropy             available entropy               NULL
 * gid                 GID of current user             NULL
 * hostname            hostname                        NULL
 * ipv4                IPv4 address                    interface name (eth0)
 * ipv6                IPv6 address                    interface name (eth0)
 * kernel_release      `uname -r`                      NULL
 * keyboard_indicators caps/num lock indicators        format string (c?n?)
 *                                                     see keyboard_indicators.c
 * keymap              layout (variant) of current     NULL
 *                     keymap
 * load_avg            load average                    NULL
 * netspeed_rx         receive network speed           interface name (wlan0)
 * netspeed_tx         transfer network speed          interface name (wlan0)
 * num_files           number of files in a directory  path
 *                                                     (/home/foo/Inbox/cur)
 * ram_free            free memory in GB               NULL
 * ram_perc            memory usage in percent         NULL
 * ram_total           total memory size in GB         NULL
 * ram_used            used memory in GB               NULL
 * run_command         custom shell command            command (echo foo)
 * swap_free           free swap in GB                 NULL
 * swap_perc           swap usage in percent           NULL
 * swap_total          total swap size in GB           NULL
 * swap_used           used swap in GB                 NULL
 * temp                temperature in degree celsius   sensor file
 *                                                     (/sys/class/thermal/...)
 *                                                     NULL on OpenBSD
 *                                                     thermal zone on FreeBSD
 *                                                     (tz0, tz1, etc.)
 * uid                 UID of current user             NULL
 * up                  interface is running            interface name (eth0)
 * uptime              system uptime                   NULL
 * username            username of current user        NULL
 * vol_perc            OSS/ALSA volume in percent      mixer file (/dev/mixer)
 *                                                     NULL on OpenBSD/FreeBSD
 * wifi_essid          WiFi ESSID                      interface name (wlan0)
 * wifi_perc           WiFi signal in percent          interface name (wlan0)
 */
static const char get_cpu_temp[] =
    "sensors coretemp-isa-0000 | awk -F: '{ print $2 }' | sed -n '3p' | sed -r "
    "'s/[^0-9]*([0-9](.*)°C  ).*/\\1/'";
static const char get_nvidia_temp[] =
    "nvidia-settings -q gpucoretemp -t | head -n 1";
static const char pipewire_volume[] = "pipewire-volume";
//static const char wlan[] = "python3 -u ~/.config/scripts/wlan.py";
static const char wlan[] = "wlan";
static const char get_mpd_info[] = "mpd-info";
static const struct arg args[] = {
	/* function format          argument */
	{cpu_perc,    " \uf2db %s%%", NULL},
	{run_command, " \uf2c8 %s",   get_cpu_temp},
	{run_command, " \uf17c %s \u2103",   get_nvidia_temp},
	{ram_perc,    " \uefc5 %s%%",  NULL},
	{disk_perc,   " \uf0a0 %s%%", "/"},
//	{netspeed_rx, " \uf063 %s ",     "enp4s0"},
//	{netspeed_tx, " \uf062 %s ",     "enp4s0"},
	{run_command, " %s ", wlan},
	{run_command, " %s",  pipewire_volume},
	{run_command, " \uf001 %s ", get_mpd_info},
	{datetime,    " %s ",           "\ueab0 %F \ue383 %T" },
};
