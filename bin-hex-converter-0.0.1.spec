%define _unpackaged_files_terminate_build 1
Name:	bin-hex-converter
Version: 0.0.1
Release: alt1
Source: %name-%version.tar.gz
License: MIT
Summary: Simple integer number converter
Group: Other
BuildRequires: autoconf automake gettext-tools pandoc help2man doxygen autoconf-archive libcheck-devel gcc-c++


%description
A command-line utility for converting integer numbers between different
number systems (such as binary, octal, decimal, and hexadecimal).

%package -n lib%name
Summary:    Shared library for converting integer numbers
Group:      Other
%description -n lib%name
A C++ library for converting integer numbers
between different number systems



%package -n lib%name-devel
Summary:    Development files for lib%name
Group:      Other
%description -n lib%name-devel
A package that contains header files and development libraries
needed to build C++ applications using lib%name.


%prep
%setup

%build
%autoreconf
%configure --disable-rpath
%make_build

%install
%makeinstall_std
%find_lang %name

%files -f %name.lang
%doc %_defaultdocdir/%name
%_man1dir/*
%_bindir/%name

%files -n lib%name
%_libdir/lib%name.so.*

%files -n lib%name-devel
%_includedir/*
%_libdir/lib%name.so
%doc %_defaultdocdir/%name
