# Captura la ventana mas grande de un proceso, sin traerla al frente
param([int]$Id,[string]$Titulo,[string]$Salida)
Add-Type -AssemblyName System.Drawing
Add-Type 'using System;using System.Text;using System.Runtime.InteropServices;public struct RR{public int l,t,r,b;}public class WW{public delegate bool F(IntPtr h,IntPtr p);[DllImport("user32.dll")]public static extern bool EnumWindows(F f,IntPtr p);[DllImport("user32.dll")]public static extern uint GetWindowThreadProcessId(IntPtr h,out uint p);[DllImport("user32.dll")]public static extern bool IsWindowVisible(IntPtr h);[DllImport("user32.dll")]public static extern int GetWindowText(IntPtr h,StringBuilder s,int n);[DllImport("user32.dll")]public static extern bool GetWindowRect(IntPtr h,out RR r);[DllImport("user32.dll")]public static extern bool PrintWindow(IntPtr h,IntPtr d,uint f);
public static IntPtr Busca(uint id){IntPtr m=IntPtr.Zero;long a=0;EnumWindows((h,p)=>{uint q;GetWindowThreadProcessId(h,out q);if(q==id&&IsWindowVisible(h)){RR r;GetWindowRect(h,out r);var s=new StringBuilder(200);GetWindowText(h,s,200);Console.WriteLine(s+" "+(r.r-r.l)+"x"+(r.b-r.t));long k=(long)(r.r-r.l)*(r.b-r.t);if(k>a){a=k;m=h;}}return true;},IntPtr.Zero);return m;}}'
if(!$Id){ $Id=(Get-Process Vita3K | ?{ $_.Path.Replace('\','/') -like "$Titulo/*" } | select -First 1).Id }   # solo el emulador de este proyecto
$h=[WW]::Busca($Id); if($h -eq 0){ 'sin ventana'; exit 1 }
$r=New-Object RR; [WW]::GetWindowRect($h,[ref]$r)|Out-Null
$b=New-Object Drawing.Bitmap ($r.r-$r.l),($r.b-$r.t); $g=[Drawing.Graphics]::FromImage($b); $d=$g.GetHdc(); [WW]::PrintWindow($h,$d,2)|Out-Null; $g.ReleaseHdc($d); $b.Save([IO.Path]::GetFullPath($Salida,(Get-Location).Path))
